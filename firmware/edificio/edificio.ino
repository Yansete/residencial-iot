/*
  ============================================================
   EDIFICIO RESIDENCIAL IoT  -  ESP32  (local + nube EMQX)
  ============================================================
   LOCAL : http://<IP del LCD>  o  http://edificio.local   (funciona sin internet)
   NUBE  : pagina en Vercel conectada a EMQX                (cuando hay internet)

   USUARIOS (mismos nombres en el panel local y en EMQX):
     admin   -> controla todo y ve toda la actividad
     depto2  -> solo luces del piso 2 y su actividad
     depto3  -> solo luces del piso 3 y su actividad
     depto4  -> solo luces del piso 4 y su actividad
   Tarjeta RFID 1 -> depto2, tarjeta 2 -> depto3, tarjeta 3 -> depto4

   CONEXION DE LUCES (cada LED):
     GPIO del piso -> pata larga LED -> pata corta -> resistencia 220 -> GND
     Piso 2 = GPIO 4 | Piso 3 = GPIO 16 | Piso 4 = GPIO 17

   ALIMENTACION: 5V -> servo, LCD | 3V3 -> RC522 | GND comun

   Librerias: MFRC522, ESP32Servo, LiquidCrystal I2C, PubSubClient (Nick O'Leary)

   ARCHIVOS DEL SKETCH (misma carpeta):
     edificio.ino        -> este programa
     pagina.h            -> pagina web (GENERADO desde web/index.html, no editar)
     secrets.h           -> claves reales (NO se sube a GitHub)
     secrets.example.h   -> plantilla: copiala como secrets.h y completala
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #error "Falta secrets.h: copia secrets.example.h como secrets.h y completa tus claves"
#endif
#include "pagina.h"

// ============================================================
//  CONFIGURACION
// ============================================================
// Las claves estan en secrets.h (ver secrets.example.h)
const char* WIFI_SSID = SECRET_WIFI_SSID;
const char* WIFI_PASS = SECRET_WIFI_PASS;
const char* HOSTNAME  = "edificio";

// --- Usuarios del panel local (claves en secrets.h) ---
// piso: -1 = administrador | 0 = piso 2 | 1 = piso 3 | 2 = piso 4
struct Usuario { const char* user; const char* pass; int piso; };
const int NUM_USUARIOS = 4;
const Usuario USUARIOS[NUM_USUARIOS] = {
  {"admin",  SECRET_CLAVE_ADMIN,  -1},
  {"depto2", SECRET_CLAVE_DEPTO2,  0},
  {"depto3", SECRET_CLAVE_DEPTO3,  1},
  {"depto4", SECRET_CLAVE_DEPTO4,  2}
};

// --- Nube EMQX (Overview de tu deployment) ---
const bool  USAR_NUBE = true;
const char* MQTT_HOST = SECRET_MQTT_HOST;           // Direccion del deployment
const int   MQTT_PORT = 8883;                       // MQTT over TLS
const char* MQTT_USER = SECRET_MQTT_USER;           // Usuario del dispositivo en EMQX
const char* MQTT_PASS = SECRET_MQTT_PASS;           // Su clave en EMQX

// --- RFID RC522 ---
#define RST_PIN  22
#define SS_PIN   5
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 13

// --- LCD I2C ---
#define LCD_SDA 25
#define LCD_SCL 26
#define LCD_DIR 0x27

// --- Otros pines ---
const int PIN_BUZZER = 14;
const int PIN_PUERTA = 27;
const int PIN_SERVO  = 23;

// --- Luces: un pin por piso ---
const int PISO_PINES[3] = {4, 16, 17};
const bool LUZ_ON = HIGH;

// --- Puerta ---
const int  NIVEL_ABIERTA = HIGH;
const unsigned long TIEMPO_DESBLOQUEO = 10000;
const unsigned long ANTIRREBOTE       = 100;

// --- Buzzer (true = suena con LOW) ---
const bool BUZZER_ACTIVO_BAJO = true;

// --- Sirena ---
const int SIRENA_MIN  = 600;
const int SIRENA_MAX  = 1800;
const int SIRENA_PASO = 40;
const unsigned long SIRENA_INTERVALO = 15;

// --- Pitidos ---
const int  PITIDO_FREQ = 2000;
const unsigned long PITIDO_ON  = 150;
const unsigned long PITIDO_OFF = 150;
const byte NUM_PITIDOS = 3;

// --- Cochera ---
const int SERVO_CERRADA = 0;
const int SERVO_ABIERTA = 90;
const unsigned long SERVO_TIEMPO_MS = 900;
const bool SERVO_SOLTAR = true;

// --- Tarjetas (tarjeta 1 = piso 2, tarjeta 2 = piso 3, tarjeta 3 = piso 4) ---
const byte NUM_AUTORIZADAS = 3;
const byte AUTORIZADAS[NUM_AUTORIZADAS][4] = {
  {0x85, 0x4D, 0x10, 0xAD},
  {0x12, 0x84, 0xF9, 0x06},
  {0x60, 0xBE, 0x97, 0x1B}
};

// ============================================================
//  OBJETOS Y ESTADO
// ============================================================
LiquidCrystal_I2C lcd(LCD_DIR, 16, 2);
MFRC522 rfid(SS_PIN, RST_PIN);
Servo servoCochera;
WebServer server(80);
WiFiClientSecure tls;
PubSubClient mqtt(tls);

enum Estado { BLOQUEADA, DESBLOQUEADA, ALARMA };
Estado estado = BLOQUEADA;
bool alarmaSilenciada = false;

bool puertaAbierta = false;
bool ultimaLectura = false;
unsigned long ultimoCambio = 0;
unsigned long tDesbloqueo = 0;

int sirenaFreq = SIRENA_MIN;
int sirenaDir = 1;
unsigned long tSirena = 0;

byte pitidosRestantes = 0;
bool pitidoSonando = false;
unsigned long tPitido = 0;

bool cocheraAbierta = false;
bool servoOcupado = false;
unsigned long tServo = 0;

bool piso[3] = {false, false, false};

bool tempActivo = false;
unsigned long tempHasta = 0;

bool wifiOk = false;
bool servidorIniciado = false;
unsigned long tIntentoWifi = 0;

// Sesiones del panel local (una por usuario)
String tokens[NUM_USUARIOS];

// Nube
bool cambio = true;
unsigned long tPub = 0;
unsigned long tMqtt = 0;
bool nubeOk = false;
bool nubeConfigurada = false;

// Registro de eventos. d = -1 (solo admin) o 0..2 (piso dueno del evento)
const byte MAX_EV = 16;
struct Evento { unsigned long t; byte k; int8_t d; char m[40]; };
Evento eventos[MAX_EV];
byte evN = 0;
byte evIdx = 0;

// ============================================================
//  PAGINA WEB: esta en pagina.h (generado desde web/index.html)
// ============================================================

// ============================================================
//  UTILIDADES
// ============================================================
void registrar(const char* m, byte k, int8_t d) {
  eventos[evIdx].t = millis();
  eventos[evIdx].k = k;                    // 0 info, 1 aviso, 2 alarma
  eventos[evIdx].d = d;
  strncpy(eventos[evIdx].m, m, sizeof(eventos[evIdx].m) - 1);
  eventos[evIdx].m[sizeof(eventos[evIdx].m) - 1] = 0;
  evIdx = (evIdx + 1) % MAX_EV;
  if (evN < MAX_EV) evN++;
  cambio = true;
  Serial.print("[EVENTO] ");
  Serial.println(m);
}

// ---------- LCD ----------
void escribirLCD(const char* l1, const char* l2) {
  char b1[17], b2[17];
  snprintf(b1, sizeof(b1), "%-16s", l1);
  snprintf(b2, sizeof(b2), "%-16s", l2);
  lcd.setCursor(0, 0); lcd.print(b1);
  lcd.setCursor(0, 1); lcd.print(b2);
}

void mostrar(const char* l1, const char* l2) { tempActivo = false; escribirLCD(l1, l2); }

void mostrarTemp(const char* l1, const char* l2, unsigned long ms) {
  escribirLCD(l1, l2);
  tempActivo = true;
  tempHasta = millis() + ms;
}

void pantallaActual() {
  switch (estado) {
    case BLOQUEADA:    mostrar("Puerta bloqueada", "Pase su tarjeta"); break;
    case DESBLOQUEADA: mostrar(puertaAbierta ? "Puerta abierta" : "Acceso permitido",
                               puertaAbierta ? "Bienvenido" : "Puede ingresar"); break;
    case ALARMA:       mostrar("!! ALARMA !!", "Sin autorizacion"); break;
  }
}

// ---------- Buzzer ----------
void buzzerReposo() {
  noTone(PIN_BUZZER);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, BUZZER_ACTIVO_BAJO ? HIGH : LOW);
}

void buzzerOff() { pitidosRestantes = 0; pitidoSonando = false; buzzerReposo(); }

void iniciarPitidos() {
  pitidosRestantes = NUM_PITIDOS;
  pitidoSonando = true;
  tPitido = millis();
  tone(PIN_BUZZER, PITIDO_FREQ);
}

void actualizarPitidos() {
  if (pitidosRestantes == 0) return;
  if (pitidoSonando) {
    if (millis() - tPitido >= PITIDO_ON) {
      pitidosRestantes--;
      pitidoSonando = false;
      tPitido = millis();
      if (pitidosRestantes == 0) buzzerReposo(); else noTone(PIN_BUZZER);
    }
  } else if (millis() - tPitido >= PITIDO_OFF) {
    tone(PIN_BUZZER, PITIDO_FREQ);
    pitidoSonando = true;
    tPitido = millis();
  }
}

void actualizarSirena() {
  if (millis() - tSirena < SIRENA_INTERVALO) return;
  tSirena = millis();
  sirenaFreq += sirenaDir * SIRENA_PASO;
  if (sirenaFreq >= SIRENA_MAX) { sirenaFreq = SIRENA_MAX; sirenaDir = -1; }
  if (sirenaFreq <= SIRENA_MIN) { sirenaFreq = SIRENA_MIN; sirenaDir =  1; }
  tone(PIN_BUZZER, sirenaFreq);
}

// ---------- Luces ----------
void aplicarLuces() {
  for (int p = 0; p < 3; p++)
    digitalWrite(PISO_PINES[p], piso[p] ? LUZ_ON : !LUZ_ON);
  cambio = true;
}

void iniciarLuces() {
  for (int p = 0; p < 3; p++) pinMode(PISO_PINES[p], OUTPUT);
  aplicarLuces();
}

// ---------- Cochera ----------
void moverCochera(bool abrir) {
  cocheraAbierta = abrir;
  if (!servoCochera.attached()) servoCochera.attach(PIN_SERVO, 500, 2400);
  servoCochera.write(abrir ? SERVO_ABIERTA : SERVO_CERRADA);
  servoOcupado = true;
  tServo = millis();
  cambio = true;
}

void actualizarServo() {
  if (servoOcupado && millis() - tServo >= SERVO_TIEMPO_MS) {
    servoOcupado = false;
    if (SERVO_SOLTAR) servoCochera.detach();
  }
}

// ---------- RFID ----------
int indiceAutorizada() {
  if (rfid.uid.size != 4) return -1;
  for (byte t = 0; t < NUM_AUTORIZADAS; t++) {
    bool igual = true;
    for (byte i = 0; i < 4; i++)
      if (rfid.uid.uidByte[i] != AUTORIZADAS[t][i]) { igual = false; break; }
    if (igual) return t;
  }
  return -1;
}

void uidTexto(char* out, size_t n) {
  out[0] = 0;
  for (byte i = 0; i < rfid.uid.size && strlen(out) + 4 < n; i++) {
    char b[4];
    snprintf(b, sizeof(b), i ? ":%02X" : "%02X", rfid.uid.uidByte[i]);
    strcat(out, b);
  }
}

// ---------- Puerta ----------
bool actualizarPuerta() {
  bool lectura = (digitalRead(PIN_PUERTA) == NIVEL_ABIERTA);
  if (lectura != ultimaLectura) { ultimaLectura = lectura; ultimoCambio = millis(); }
  if (lectura != puertaAbierta && millis() - ultimoCambio > ANTIRREBOTE) {
    puertaAbierta = lectura;
    cambio = true;
    return true;
  }
  return false;
}

void bloquear() { estado = BLOQUEADA; alarmaSilenciada = false; buzzerOff(); cambio = true; }

void desbloquear(int tarjetaIdx) {
  estado = DESBLOQUEADA;
  alarmaSilenciada = false;
  buzzerOff();
  tDesbloqueo = millis();
  char m[40];
  snprintf(m, sizeof(m), "Ingreso con tarjeta (Piso %d)", tarjetaIdx + 2);
  registrar(m, 0, tarjetaIdx < 3 ? tarjetaIdx : -1);   // Lo ve el admin y ese departamento
  mostrar("Acceso permitido", puertaAbierta ? "Puerta abierta" : "Puede ingresar");
}

void activarAlarma() {
  estado = ALARMA;
  alarmaSilenciada = false;
  pitidosRestantes = 0;
  pitidoSonando = false;
  sirenaFreq = SIRENA_MIN;
  sirenaDir = 1;
  tSirena = 0;
  registrar("ALARMA: puerta abierta sin tarjeta", 2, -1);
  mostrar("!! ALARMA !!", "Sin autorizacion");
}

// ============================================================
//  PERMISOS Y COMANDOS (los usa el panel local y la nube)
// ============================================================
// Devuelve true si el usuario u puede hacer la accion
bool ejecutar(int u, const char* a, int p, int v, const char* origen) {
  bool admin = (USUARIOS[u].piso < 0);
  char m[40];

  if (!strcmp(a, "piso")) {
    if (p < 0 || p > 2) return false;
    if (!admin && USUARIOS[u].piso != p) return false;     // Solo su departamento
    piso[p] = (v != 0);
    aplicarLuces();
    snprintf(m, sizeof(m), "Piso %d: luces %s (%s)", p + 2, v ? "ON" : "OFF", USUARIOS[u].user);
    registrar(m, 0, p);
    return true;
  }

  if (!admin) return false;                                // Lo demas es solo del admin

  if (!strcmp(a, "luces")) {
    for (int k = 0; k < 3; k++) piso[k] = (v != 0);
    aplicarLuces();
    registrar(v ? "Todas las luces encendidas" : "Todas las luces apagadas", 0, -1);
    return true;
  }
  if (!strcmp(a, "cochera")) {
    moverCochera(v != 0);
    snprintf(m, sizeof(m), "Cochera %s (%s)", v ? "abierta" : "cerrada", origen);
    registrar(m, 0, -1);
    return true;
  }
  if (!strcmp(a, "silenciar")) {
    if (estado == ALARMA && !alarmaSilenciada) {
      alarmaSilenciada = true;
      buzzerOff();
      registrar("Alarma silenciada", 1, -1);
    }
    return true;
  }
  return false;
}

// Agrega texto a un JSON escapando comillas y barras
void jsonTexto(String& j, const char* s) {
  for (; *s; s++) {
    if (*s == '"' || *s == '\\') j += '\\';
    if ((unsigned char)*s >= 0x20) j += *s;
  }
}

// Estado en JSON segun lo que puede ver cada usuario
String estadoJSON(int u) {
  bool admin = (USUARIOS[u].piso < 0);
  int miPiso = USUARIOS[u].piso;
  String j;
  j.reserve(1800);
  j += "{\"rol\":\"";  j += admin ? "admin" : "depto";
  j += "\",\"nom\":\""; j += USUARIOS[u].user;
  j += "\",\"piso\":";  j += String(miPiso);
  j += ",\"ip\":\"";    j += WiFi.localIP().toString();
  j += "\",\"rssi\":";  j += String(WiFi.RSSI());
  j += ",\"up\":";      j += String(millis() / 1000);
  j += ",\"nube\":";    j += nubeOk ? "true" : "false";
  if (admin) {
    const char* est = (estado == ALARMA) ? "alarma" : (estado == DESBLOQUEADA) ? "desbloqueada" : "bloqueada";
    j += ",\"est\":\""; j += est;
    j += "\",\"ab\":";  j += puertaAbierta ? "true" : "false";
    j += ",\"sil\":";   j += alarmaSilenciada ? "true" : "false";
    j += ",\"coch\":";  j += cocheraAbierta ? "true" : "false";
  }
  j += ",\"pisos\":[";
  for (int p = 0; p < 3; p++) {
    if (p) j += ",";
    if (admin || p == miPiso) j += piso[p] ? "1" : "0";
    else j += "-1";                                        // No visible para este usuario
  }
  j += "],\"log\":[";
  bool primero = true;
  for (byte k = 0; k < evN; k++) {
    byte idx = (evIdx + MAX_EV - 1 - k) % MAX_EV;          // Del mas nuevo al mas viejo
    if (!admin && eventos[idx].d != miPiso) continue;      // Solo su propia actividad
    if (!primero) j += ",";
    primero = false;
    j += "{\"t\":";   j += String(eventos[idx].t / 1000);
    j += ",\"k\":";   j += String(eventos[idx].k);
    j += ",\"m\":\""; jsonTexto(j, eventos[idx].m); j += "\"}";
  }
  j += "]}";
  return j;
}

// ============================================================
//  NUBE (EMQX por MQTT)
// ============================================================
// Temas:
//   edificio/estado/<usuario>  -> el ESP32 publica lo que ve cada usuario
//   edificio/cmd/<usuario>     -> la web envia "accion,piso,valor"
//   edificio/online            -> 1 conectado / 0 desconectado
void alLlegarMensaje(char* topic, byte* payload, unsigned int len) {
  const char* nombre = strrchr(topic, '/');
  if (!nombre) return;
  nombre++;
  int u = -1;
  for (int i = 0; i < NUM_USUARIOS; i++) if (!strcmp(nombre, USUARIOS[i].user)) u = i;
  if (u < 0) return;

  char buf[40];
  unsigned int n = len < sizeof(buf) - 1 ? len : sizeof(buf) - 1;
  memcpy(buf, payload, n);
  buf[n] = 0;

  char a[12] = "";
  int p = -1, v = 0;
  if (sscanf(buf, "%11[^,],%d,%d", a, &p, &v) >= 1) {
    if (!ejecutar(u, a, p, v, "web")) {
      Serial.print("[NUBE] Comando sin permiso de ");
      Serial.println(USUARIOS[u].user);
    }
  }
  cambio = true;
}

void publicarNube() {
  if (!mqtt.connected()) return;
  char t[40];
  for (int u = 0; u < NUM_USUARIOS; u++) {
    String j = estadoJSON(u);
    snprintf(t, sizeof(t), "edificio/estado/%s", USUARIOS[u].user);
    mqtt.publish(t, (const uint8_t*)j.c_str(), j.length(), true);   // retenido
  }
}

// Explica en el Monitor Serie por que fallo la conexion a EMQX
const char* textoEstadoMqtt(int e) {
  switch (e) {
    case -4: return "sin respuesta del servidor (timeout)";
    case -3: return "conexion perdida";
    case -2: return "no se pudo abrir la conexion TCP/TLS";
    case -1: return "desconectado";
    case  1: return "protocolo rechazado";
    case  2: return "client id rechazado";
    case  3: return "servidor no disponible";
    case  4: return "usuario o clave incorrectos (revisa SECRET_MQTT_USER/PASS)";
    case  5: return "no autorizado (usuario o clave de esp32 en EMQX)";
    default: return "desconocido";
  }
}

void diagnosticarNube() {
  Serial.print("[NUBE] Host: ["); Serial.print(MQTT_HOST); Serial.print("]  puerto ");
  Serial.println(MQTT_PORT);
  Serial.print("[NUBE] Memoria libre: "); Serial.println(ESP.getFreeHeap());

  // 1) DNS
  IPAddress ipNube;
  if (!WiFi.hostByName(MQTT_HOST, ipNube)) {
    Serial.println("[NUBE] PASO 1 FALLA: no se resuelve el nombre. Revisa SECRET_MQTT_HOST (sin mqtts://, sin puerto, sin espacios)");
    return;
  }
  Serial.print("[NUBE] PASO 1 OK: DNS -> "); Serial.println(ipNube);

  // 2) TCP simple al puerto 8883 (sin TLS)
  WiFiClient prueba;
  if (!prueba.connect(ipNube, MQTT_PORT, 5000)) {
    Serial.println("[NUBE] PASO 2 FALLA: el puerto 8883 no responde. Tu red WiFi lo esta bloqueando -> prueba con el hotspot del celular");
    return;
  }
  prueba.stop();
  Serial.println("[NUBE] PASO 2 OK: el puerto 8883 esta abierto");

  // 3) TLS
  char err[120] = "";
  tls.lastError(err, sizeof(err));
  Serial.print("[NUBE] PASO 3 FALLA en TLS: "); Serial.println(err[0] ? err : "(sin detalle)");
#ifdef SECRET_MQTT_CA
  Serial.println("[NUBE] Estas usando SECRET_MQTT_CA: comentalo en secrets.h y prueba de nuevo");
#endif
}

void vigilarNube() {
  if (!USAR_NUBE || !nubeConfigurada || !wifiOk) { nubeOk = false; return; }

  if (mqtt.connected()) {
    mqtt.loop();
    if ((cambio && millis() - tPub > 300) || millis() - tPub > 15000) {
      cambio = false;
      tPub = millis();
      publicarNube();
    }
    return;
  }

  if (nubeOk) {                                            // Se acaba de caer
    nubeOk = false;
    registrar("Nube desconectada", 1, -1);
  }
  if (millis() - tMqtt < 15000) return;                    // Reintenta cada 15 s
  tMqtt = millis();

  char id[32];
  snprintf(id, sizeof(id), "edificio-%08X", (uint32_t)ESP.getEfuseMac());
  Serial.println("[NUBE] Conectando a EMQX...");
  if (mqtt.connect(id, MQTT_USER, MQTT_PASS, "edificio/online", 1, true, "0")) {
    nubeOk = true;
    mqtt.publish("edificio/online", "1", true);
    mqtt.subscribe("edificio/cmd/+", 1);
    registrar("Nube conectada (EMQX)", 0, -1);
    cambio = true;
  } else {
    int e = mqtt.state();
    Serial.print("[NUBE] Fallo, codigo ");
    Serial.print(e);
    Serial.print(": ");
    Serial.println(textoEstadoMqtt(e));
    if (e == -2) diagnosticarNube();
  }
}

// ============================================================
//  WIFI
// ============================================================
void iniciarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  tIntentoWifi = millis();
}

void vigilarWiFi() {
  bool ok = (WiFi.status() == WL_CONNECTED);
  if (ok && !wifiOk) {
    wifiOk = true;
    String ip = WiFi.localIP().toString();
    Serial.print("WiFi conectado. IP: ");
    Serial.println(ip);
    MDNS.end();
    if (MDNS.begin(HOSTNAME)) MDNS.addService("http", "tcp", 80);
    if (!servidorIniciado) { server.begin(); servidorIniciado = true; }
    char m[40];
    snprintf(m, sizeof(m), "WiFi conectado: %s", ip.c_str());
    registrar(m, 0, -1);
    if (!tempActivo && estado != ALARMA) mostrarTemp("WiFi conectado", ip.c_str(), 5000);
    tMqtt = millis() - 14000;                              // Intenta la nube enseguida
  } else if (!ok && wifiOk) {
    wifiOk = false;
    tIntentoWifi = millis();
    registrar("WiFi desconectado", 1, -1);
  }
  if (!ok && millis() - tIntentoWifi > 20000) {
    tIntentoWifi = millis();
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
}

// ============================================================
//  SERVIDOR WEB LOCAL
// ============================================================
// Devuelve el usuario de la sesion (cookie) o -1
int usuarioSesion() {
  if (!server.hasHeader("Cookie")) return -1;
  String c = server.header("Cookie");
  int i = c.indexOf("sesion=");
  if (i < 0) return -1;
  i += 7;
  int f = c.indexOf(';', i);
  String tk = (f < 0) ? c.substring(i) : c.substring(i, f);
  tk.trim();
  if (tk.length() == 0) return -1;
  for (int u = 0; u < NUM_USUARIOS; u++) if (tokens[u].length() && tokens[u] == tk) return u;
  return -1;
}

void enviarEstado(int u) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", estadoJSON(u));
}

void hRaiz() {
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", PAGINA);
}

void hLogin() {
  String u = server.arg("u"), p = server.arg("p");
  for (int i = 0; i < NUM_USUARIOS; i++) {
    if (u == USUARIOS[i].user && p == USUARIOS[i].pass) {
      if (tokens[i].length() == 0) {
        char tk[17];
        snprintf(tk, sizeof(tk), "%08x%08x", (unsigned)esp_random(), (unsigned)esp_random());
        tokens[i] = tk;
      }
      server.sendHeader("Set-Cookie", "sesion=" + tokens[i] + "; Path=/; HttpOnly; Max-Age=86400");
      char m[40];
      snprintf(m, sizeof(m), "Inicio de sesion: %s", USUARIOS[i].user);
      registrar(m, 0, USUARIOS[i].piso);
      enviarEstado(i);
      return;
    }
  }
  delay(300);                                              // Frena intentos rapidos
  server.send(401, "text/plain", "credenciales invalidas");
}

void hSalir() {
  int u = usuarioSesion();
  if (u >= 0) tokens[u] = "";                              // Cierra sus sesiones
  server.sendHeader("Set-Cookie", "sesion=; Path=/; Max-Age=0");
  server.send(200, "text/plain", "ok");
}

void hEstado() {
  int u = usuarioSesion();
  if (u < 0) { server.send(401, "text/plain", "inicie sesion"); return; }
  enviarEstado(u);
}

void hCmd() {
  int u = usuarioSesion();
  if (u < 0) { server.send(401, "text/plain", "inicie sesion"); return; }
  String a = server.arg("a");
  int p = server.arg("p").toInt(), v = server.arg("v").toInt();
  if (!ejecutar(u, a.c_str(), p, v, "local")) { server.send(403, "text/plain", "sin permiso"); return; }
  enviarEstado(u);
}

void hNoEncontrado() { server.send(404, "text/plain", "No encontrado"); }

// ============================================================
//  SETUP
// ============================================================
void setup() {
  Serial.begin(115200);
  buzzerReposo();
  iniciarLuces();
  pinMode(PIN_PUERTA, INPUT_PULLUP);

  Wire.begin(LCD_SDA, LCD_SCL);
  lcd.init();
  lcd.backlight();
  mostrar("Residencial IoT", "Iniciando...");

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  rfid.PCD_Init();
  byte versionRC522 = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  bool rfidOk = (versionRC522 != 0x00 && versionRC522 != 0xFF);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servoCochera.setPeriodHertz(50);
  moverCochera(false);

  delay(100);
  puertaAbierta = ultimaLectura = (digitalRead(PIN_PUERTA) == NIVEL_ABIERTA);
  bloquear();
  registrar("Sistema iniciado", 0, -1);
  mostrarTemp("Sistema listo", puertaAbierta ? "Cierre la puerta" : "Puerta bloqueada", 2500);
  if (!rfidOk) {
    registrar("RC522 no responde: revise cables", 2, -1);
    mostrarTemp("Lector RFID sin", "respuesta: cables", 5000);
  }

  // Nube
  nubeConfigurada = strlen(MQTT_HOST) > 0 && !strstr(MQTT_HOST, "TU-SERVIDOR");
  if (USAR_NUBE && !nubeConfigurada) Serial.println("[NUBE] Configura SECRET_MQTT_HOST en secrets.h");
#ifdef SECRET_MQTT_CA
  tls.setCACert(SECRET_MQTT_CA);           // Verifica el certificado del servidor EMQX
#else
  tls.setInsecure();                       // Cifrado sin verificar certificado
#endif
  tls.setHandshakeTimeout(15);             // Redes lentas: mas tiempo para el TLS
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(alLlegarMensaje);
  mqtt.setBufferSize(2048);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(15);

  // Web local
  const char* cabeceras[] = {"Cookie"};
  server.collectHeaders(cabeceras, 1);
  server.on("/", HTTP_GET, hRaiz);
  server.on("/api/login", HTTP_POST, hLogin);
  server.on("/api/salir", HTTP_POST, hSalir);
  server.on("/api/estado", HTTP_GET, hEstado);
  server.on("/api/cmd", HTTP_POST, hCmd);
  server.onNotFound(hNoEncontrado);
  iniciarWiFi();
}

// ============================================================
//  LOOP
// ============================================================
void loop() {
  if (servidorIniciado) server.handleClient();
  vigilarWiFi();
  vigilarNube();

  bool cambioPuerta = actualizarPuerta();
  actualizarPitidos();
  actualizarServo();

  bool tarjeta = false;
  int idx = -1;
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    idx = indiceAutorizada();
    tarjeta = (idx >= 0);
    if (!tarjeta) {
      char uid[24], m[40];
      uidTexto(uid, sizeof(uid));
      snprintf(m, sizeof(m), "Tarjeta no autorizada %s", uid);
      registrar(m, 1, -1);
      mostrarTemp("Tarjeta no", "autorizada", 2000);
      if (estado != ALARMA) iniciarPitidos();
    }
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  if (tempActivo && millis() > tempHasta) { tempActivo = false; pantallaActual(); }

  switch (estado) {
    case BLOQUEADA:
      if (tarjeta) desbloquear(idx);
      else if (cambioPuerta && puertaAbierta) activarAlarma();
      break;

    case DESBLOQUEADA:
      if (cambioPuerta) {
        if (puertaAbierta) {
          registrar("Puerta abierta (autorizada)", 0, -1);
          mostrar("Puerta abierta", "Bienvenido");
        } else {
          bloquear();
          registrar("Puerta cerrada y bloqueada", 0, -1);
          mostrarTemp("Puerta cerrada", "Bloqueada", 2000);
        }
      } else if (!puertaAbierta && millis() - tDesbloqueo >= TIEMPO_DESBLOQUEO) {
        bloquear();
        registrar("Tiempo agotado: puerta bloqueada", 0, -1);
        mostrarTemp("Tiempo agotado", "Puerta bloqueada", 2000);
      }
      break;

    case ALARMA:
      if (tarjeta) desbloquear(idx);
      else if (cambioPuerta && !puertaAbierta) {
        bloquear();
        registrar("Alarma detenida: puerta cerrada", 0, -1);
        mostrarTemp("Puerta cerrada", "Alarma detenida", 2500);
      } else if (!alarmaSilenciada) actualizarSirena();
      break;
  }
}