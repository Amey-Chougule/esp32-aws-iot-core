#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// Wi-Fi credentials, AWS endpoint, topic, client ID and certificates live in
// secrets.h (git-ignored). Copy secrets.example.h -> secrets.h and fill it in.
#include "secrets.h"

// =====================================================
// MQTT
// =====================================================

WiFiClientSecure net;
PubSubClient mqttClient(net);


// =====================================================
// CONNECT TO WIFI
// =====================================================

void connectWiFi()
{
    Serial.print("Connecting to WiFi");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected");

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());
}


// =====================================================
// CONNECT TO AWS IOT
// =====================================================

void connectAWS()
{
    while (!mqttClient.connected())
    {
        Serial.print("Connecting to AWS IoT Core...");

        if (mqttClient.connect(CLIENT_ID))
        {
            Serial.println("CONNECTED");

            // Optional subscription
            mqttClient.subscribe(
                "devices/ESP32_SENSOR_001/config"
            );
        }
        else
        {
            Serial.print("FAILED, MQTT state = ");
            Serial.println(mqttClient.state());

            delay(5000);
        }
    }
}


// =====================================================
// MQTT CALLBACK
// =====================================================

void mqttCallback(char* topic, byte* payload, unsigned int length)
{
    Serial.print("Message received on: ");
    Serial.println(topic);

    Serial.print("Message: ");

    for (unsigned int i = 0; i < length; i++)
    {
        Serial.print((char)payload[i]);
    }

    Serial.println();
}


// =====================================================
// SETUP
// =====================================================

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println(" ESP32 AWS IoT Sensor Device");
    Serial.println("================================");

    // Connect WiFi
    connectWiFi();

    // Configure TLS certificates
    net.setCACert(AWS_ROOT_CA);
    net.setCertificate(DEVICE_CERTIFICATE);
    net.setPrivateKey(PRIVATE_KEY);

    // Configure MQTT
    mqttClient.setServer(
        AWS_IOT_ENDPOINT,
        8883
    );

    mqttClient.setCallback(mqttCallback);

    // Connect AWS
    connectAWS();
}


// =====================================================
// LOOP
// =====================================================

void loop()
{
    // Reconnect if needed
    if (!mqttClient.connected())
    {
        connectAWS();
    }

    mqttClient.loop();

    // =================================================
    // RANDOM SENSOR VALUES
    // =================================================

    float temperature = random(200, 351) / 10.0;  // 20.0 - 35.0 °C
    float humidity    = random(300, 901) / 10.0;  // 30.0 - 90.0 %
    float battery     = random(700, 1001) / 10.0; // 70.0 - 100.0 %

    // =================================================
    // CREATE JSON
    // =================================================

    String payload = "{";

    payload += "\"device_id\":\"ESP32-001\",";
    payload += "\"temperature\":" + String(temperature, 1) + ",";
    payload += "\"humidity\":" + String(humidity, 1) + ",";
    payload += "\"battery_soc\":" + String(battery, 1);

    payload += "}";

    // =================================================
    // PUBLISH
    // =================================================

    Serial.println("Publishing:");
    Serial.println(payload);

    if (mqttClient.publish(MQTT_TOPIC, payload.c_str()))
    {
        Serial.println("Published successfully!");
    }
    else
    {
        Serial.println("Publish failed!");
    }

    // Wait 5 seconds
    delay(5000);
}
