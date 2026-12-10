// ============================================================
//  PLANTILLA DE CLAVES
//  1) Copia este archivo en la misma carpeta con el nombre secrets.h
//  2) Completa tus datos reales en secrets.h
//  secrets.h esta en .gitignore: nunca se sube a GitHub.
// ============================================================
#pragma once

// --- WiFi del edificio ---
#define SECRET_WIFI_SSID     "NOMBRE_DE_TU_WIFI"
#define SECRET_WIFI_PASS     "CLAVE_DE_TU_WIFI"

// --- Claves del panel LOCAL (http://edificio.local) ---
// Pueden ser iguales a las de EMQX para no confundir a los usuarios.
#define SECRET_CLAVE_ADMIN   "cambia-esta-clave"
#define SECRET_CLAVE_DEPTO2  "cambia-esta-clave"
#define SECRET_CLAVE_DEPTO3  "cambia-esta-clave"
#define SECRET_CLAVE_DEPTO4  "cambia-esta-clave"

// --- EMQX (Overview del deployment) ---
// Solo el host, sin "mqtts://" ni puerto. Ej: "abc123.ala.us-east-1.emqxsl.com"
#define SECRET_MQTT_HOST     "TU-SERVIDOR.emqxsl.com"
#define SECRET_MQTT_USER     "esp32"
#define SECRET_MQTT_PASS     "CLAVE_DEL_ESP32_EN_EMQX"

// --- (Opcional) Certificado CA de EMQX para verificar el servidor ---
// Descargalo en Overview -> "CA Certificate" y pegalo asi.
// Si no lo defines, la conexion igual va cifrada, pero sin verificar el servidor.
// #define SECRET_MQTT_CA \
// "-----BEGIN CERTIFICATE-----\n" \
// "MIIDjjCCAnagAwIBAgIQ...\n" \
// "-----END CERTIFICATE-----\n"
