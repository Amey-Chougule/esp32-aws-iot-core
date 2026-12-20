#pragma once
#include <pgmspace.h>

// =====================================================
// Copy this file to "secrets.h" (same folder) and fill in your values.
// secrets.h is listed in .gitignore - never commit it.
// =====================================================

// ---------------- WIFI ----------------
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ---------------- AWS IoT ----------------
// AWS Console -> IoT Core -> Settings -> Device data endpoint
const char* AWS_IOT_ENDPOINT = "xxxxxxxxxxxxxx-ats.iot.<region>.amazonaws.com";

const char* MQTT_TOPIC = "iot/devices/ESP32-001/telemetry";

// Must match the Thing name / policy-allowed client ID
const char* CLIENT_ID = "ESP32-001";

// ---------------- Amazon Root CA 1 ----------------
// https://www.amazontrust.com/repository/AmazonRootCA1.pem
static const char AWS_ROOT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
PASTE AmazonRootCA1.pem HERE
-----END CERTIFICATE-----
)EOF";

// ---------------- Device certificate ----------------
// xxxxxxxx-certificate.pem.crt downloaded when creating the Thing
static const char DEVICE_CERTIFICATE[] PROGMEM = R"KEY(
-----BEGIN CERTIFICATE-----
PASTE DEVICE CERTIFICATE HERE
-----END CERTIFICATE-----
)KEY";

// ---------------- Device private key ----------------
// xxxxxxxx-private.pem.key downloaded when creating the Thing
static const char PRIVATE_KEY[] PROGMEM = R"KEY(
-----BEGIN RSA PRIVATE KEY-----
PASTE DEVICE PRIVATE KEY HERE
-----END RSA PRIVATE KEY-----
)KEY";
