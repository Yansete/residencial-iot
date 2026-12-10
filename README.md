# Residencial IoT – ESP32 + EMQX + Vercel

Control de un edificio residencial con ESP32: puerta con RFID y sensor magnético, alarma, cochera con servomotor, luces por piso y cámara ESP32-CAM.

- **Panel local**: `http://edificio.local` o `http://<IP del LCD>`. Funciona sin internet.
- **Panel en la nube**: página estática en Vercel que habla con el ESP32 a través de EMQX (MQTT sobre WebSocket seguro).

La misma página (`web/index.html`) sirve para los dos modos: si se abre por `https` (Vercel) usa EMQX; si se abre por `http` (ESP32) usa la API local.

```
┌────────────┐  wss:8084  ┌──────────┐  mqtts:8883  ┌────────┐
│ Vercel     │ ─────────► │  EMQX    │ ◄─────────── │ ESP32  │
│ index.html │ ◄───────── │  Cloud   │ ───────────► │        │
└────────────┘            └──────────┘              └────────┘
                                                        ▲ http (red local)
                                              navegador ┘
```

## Estructura

```
firmware/edificio/
  edificio.ino          programa del ESP32
  pagina.h              página web embebida (GENERADA, no editar)
  secrets.example.h     plantilla de claves -> copiar como secrets.h
web/
  index.html            página web (fuente única)
  vercel.json           cabeceras para Vercel
tools/
  generar_pagina.py     copia web/index.html dentro de pagina.h
.github/workflows/
  verificar.yml         comprueba que pagina.h esté sincronizado
```

## Usuarios

| Usuario | Permisos | Tarjeta RFID |
|---|---|---|
| `admin`  | Todo: puerta, alarma, cochera, todas las luces, cámara (solo local) | – |
| `depto2` | Luces del piso 2 y su actividad | Tarjeta 1 |
| `depto3` | Luces del piso 3 y su actividad | Tarjeta 2 |
| `depto4` | Luces del piso 4 y su actividad | Tarjeta 3 |

Los nombres deben ser **idénticos** en `edificio.ino`, en EMQX y al iniciar sesión.

## 1. EMQX Cloud (Serverless)

1. Crear un deployment Serverless. En **Overview** anotar:
   - *Address* (ej. `abc123.ala.us-east-1.emqxsl.com`)
   - Puerto MQTT over TLS: **8883** (lo usa el ESP32)
   - Puerto WebSocket over TLS: **8084** (lo usa la página)
2. **Access Control → Authentication**: crear los usuarios `esp32`, `admin`, `depto2`, `depto3`, `depto4` con sus contraseñas.
3. **Access Control → Authorization**: sin estas reglas, cualquier departamento podría leer el estado del admin o enviar comandos como admin. Reglas por usuario:

| Usuario | Acción | Tema | Permiso |
|---|---|---|---|
| `esp32`  | Publish   | `edificio/estado/#`      | Allow |
| `esp32`  | Publish   | `edificio/online`        | Allow |
| `esp32`  | Subscribe | `edificio/cmd/#`         | Allow |
| `admin`  | Subscribe | `edificio/estado/admin`  | Allow |
| `admin`  | Subscribe | `edificio/online`        | Allow |
| `admin`  | Publish   | `edificio/cmd/admin`     | Allow |
| `depto2` | Subscribe | `edificio/estado/depto2` | Allow |
| `depto2` | Subscribe | `edificio/online`        | Allow |
| `depto2` | Publish   | `edificio/cmd/depto2`    | Allow |
| *(igual para `depto3` y `depto4`)* | | | |
| cada usuario | Publish & Subscribe | `#` | **Deny** (al final) |

   Prueba recomendada: con el cliente web de EMQX, conectarse como `depto2` e intentar suscribirse a `edificio/estado/admin`; debe ser rechazado.

### Temas MQTT

| Tema | Quién publica | Contenido |
|---|---|---|
| `edificio/estado/<usuario>` | ESP32 (retenido) | JSON con lo que ese usuario puede ver |
| `edificio/cmd/<usuario>`    | Página web | `accion,piso,valor` (ej. `piso,0,1`, `cochera,-1,1`) |
| `edificio/online`           | ESP32 (retenido + last will) | `1` conectado / `0` desconectado |

## 2. Firmware (ESP32)

1. Copiar `firmware/edificio/secrets.example.h` como `firmware/edificio/secrets.h` y completar WiFi, claves locales y datos de EMQX (`SECRET_MQTT_HOST` va **sin** `mqtts://` y sin puerto).
2. Abrir `firmware/edificio/edificio.ino` en Arduino IDE (placa *ESP32 Dev Module*).
3. Librerías: **MFRC522**, **ESP32Servo**, **LiquidCrystal I2C**, **PubSubClient** (Nick O'Leary).
4. Subir. En el monitor serie (115200) debe aparecer `WiFi conectado` y luego `Nube conectada (EMQX)` en la actividad.

`secrets.h` está en `.gitignore`, así que las claves no se suben a GitHub.

### Conexiones

| Componente | Pines |
|---|---|
| RC522 | SS 5, SCK 18, MISO 19, MOSI 13, RST 22, 3V3, GND |
| LCD I2C (0x27) | SDA 25, SCL 26, 5V, GND |
| Servo cochera | Señal 23, 5V, GND |
| Sensor magnético puerta | 27 (INPUT_PULLUP) y GND |
| Buzzer | 14 |
| Luces | Piso 2 = 4, Piso 3 = 16, Piso 4 = 17 (GPIO → LED → 220 Ω → GND) |

## 3. Página web en Vercel

1. En `web/index.html`, cambiar `MQTT_URL` por la dirección real:
   `wss://<Address de EMQX>:8084/mqtt`
2. Regenerar la copia del ESP32 (mantiene ambos iguales):
   ```bash
   python3 tools/generar_pagina.py
   ```
3. Subir el repositorio a GitHub.
4. En Vercel: **Add New → Project → Import** el repositorio y configurar:
   - **Root Directory**: `web`
   - **Framework Preset**: Other
   - Build Command y Output Directory: vacíos
5. Deploy. Cada `git push` vuelve a publicar la página.

La dirección de EMQX en la página no es secreta: cada usuario ingresa su propia contraseña de EMQX al iniciar sesión, y las reglas de Authorization limitan lo que puede hacer.

## Cambios en la página

Siempre se edita `web/index.html` y luego se ejecuta `python3 tools/generar_pagina.py`. La acción de GitHub **Verificar** falla si `pagina.h` no coincide con `index.html` o si `secrets.h` llegó al repositorio.

## Limitaciones conocidas

- La cámara ESP32-CAM solo se ve en el panel local (Vercel usa `https` y la cámara `http` en la red local).
- Las horas de actividad son relativas al encendido del ESP32 (no usa reloj de internet).
