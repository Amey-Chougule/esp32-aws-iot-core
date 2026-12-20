# ESP32 → AWS IoT Core (MQTT over TLS)

An Arduino sketch for the ESP32 that connects to **AWS IoT Core** over **MQTT on port 8883** using X.509 mutual TLS, and publishes sensor telemetry as JSON every 5 seconds. It also subscribes to a config topic and prints any messages it receives.

Sensor values are simulated (random) for now, so the cloud pipeline can be tested before real sensors are wired in.

## Features

- Wi-Fi connection with auto-retry
- Mutual TLS to AWS IoT Core (Amazon Root CA 1 + device certificate + private key)
- MQTT publish of JSON telemetry every 5 s
- MQTT subscribe with a message callback
- Automatic reconnect to AWS IoT if the connection drops
- Credentials kept out of source control in `secrets.h`

## Telemetry payload

Published to `iot/devices/ESP32-001/telemetry`:

```json
{
  "device_id": "ESP32-001",
  "temperature": 27.4,
  "humidity": 61.2,
  "battery_soc": 88.5
}
```

| Field | Unit | Simulated range |
|---|---|---|
| `temperature` | °C | 20.0 – 35.0 |
| `humidity` | % RH | 30.0 – 90.0 |
| `battery_soc` | % | 70.0 – 100.0 |

The device also subscribes to `devices/ESP32_SENSOR_001/config` (change it in `connectAWS()`).

## Hardware

- Any ESP32 dev board (ESP32-WROOM-32 / DevKitC etc.)
- USB cable
- 2.4 GHz Wi-Fi network

## Software requirements

- Arduino IDE 2.x (or Arduino CLI)
- **ESP32 board package** by Espressif (Boards Manager → "esp32")
- **PubSubClient** library by Nick O'Leary (Library Manager)

`WiFi.h` and `WiFiClientSecure.h` come with the ESP32 core.

## AWS IoT Core setup

1. **Create a Thing**: AWS Console → IoT Core → Manage → Things → Create (e.g. `ESP32-001`).
2. **Generate certificates**: auto-generate a certificate and download:
   - Device certificate (`…-certificate.pem.crt`)
   - Private key (`…-private.pem.key`)
   - Amazon Root CA 1 (`AmazonRootCA1.pem`)
3. **Create and attach a policy** to the certificate. Minimal example (replace region/account):

   ```json
   {
     "Version": "2012-10-17",
     "Statement": [
       { "Effect": "Allow", "Action": "iot:Connect",
         "Resource": "arn:aws:iot:REGION:ACCOUNT_ID:client/ESP32-001" },
       { "Effect": "Allow", "Action": "iot:Publish",
         "Resource": "arn:aws:iot:REGION:ACCOUNT_ID:topic/iot/devices/ESP32-001/telemetry" },
       { "Effect": "Allow", "Action": "iot:Subscribe",
         "Resource": "arn:aws:iot:REGION:ACCOUNT_ID:topicfilter/devices/ESP32_SENSOR_001/config" },
       { "Effect": "Allow", "Action": "iot:Receive",
         "Resource": "arn:aws:iot:REGION:ACCOUNT_ID:topic/devices/ESP32_SENSOR_001/config" }
     ]
   }
   ```

4. **Get your endpoint**: IoT Core → Settings → *Device data endpoint* (`xxxx-ats.iot.<region>.amazonaws.com`).

## Configure the sketch

```bash
cd esp32_AWS_iot_core
cp secrets.example.h secrets.h
```

Edit `secrets.h` and fill in:

- `WIFI_SSID`, `WIFI_PASSWORD`
- `AWS_IOT_ENDPOINT`
- `MQTT_TOPIC`, `CLIENT_ID` (must be allowed by your IoT policy)
- `AWS_ROOT_CA`, `DEVICE_CERTIFICATE`, `PRIVATE_KEY` (paste the PEM contents)

`secrets.h` is git-ignored. **Never commit certificates or private keys.**

## Build and flash

1. Open `esp32_AWS_iot_core/esp32_AWS_iot_core.ino` in Arduino IDE.
2. Select your board (e.g. *ESP32 Dev Module*) and COM port.
3. Upload, then open Serial Monitor at **115200 baud**.

Expected output:

```
================================
 ESP32 AWS IoT Sensor Device
================================
Connecting to WiFi....
WiFi connected
ESP32 IP: 192.168.x.x
Connecting to AWS IoT Core...CONNECTED
Publishing:
{"device_id":"ESP32-001","temperature":27.4,"humidity":61.2,"battery_soc":88.5}
Published successfully!
```

## Verify in AWS

AWS Console → IoT Core → **MQTT test client** → Subscribe to `iot/devices/ESP32-001/telemetry` (or `iot/#`). A message should arrive every 5 seconds.

To test the subscription, publish any message to `devices/ESP32_SENSOR_001/config` from the test client and watch the Serial Monitor.

## Troubleshooting

| Serial output | Likely cause |
|---|---|
| Stuck on `Connecting to WiFi...` | Wrong SSID/password, or a 5 GHz-only network |
| `MQTT state = -2` | Can't reach the endpoint / TLS handshake failed: check the endpoint, Root CA, cert and key |
| `MQTT state = 5` | Not authorised: policy not attached or certificate inactive |
| Connects, then drops repeatedly | `CLIENT_ID` not permitted by the policy, or another device is using the same client ID |
| `Publish failed!` | Topic not allowed by the policy, or payload larger than PubSubClient's buffer (256 bytes default, raise with `mqttClient.setBufferSize()`) |

## Project structure

```
.
├── esp32_AWS_iot_core/
│   ├── esp32_AWS_iot_core.ino   # Main sketch
│   ├── secrets.example.h        # Template for credentials
│   └── secrets.h                # Your credentials (git-ignored, not in repo)
├── .gitignore
└── README.md
```

## Roadmap

- Replace simulated values with real sensors (e.g. DHT22 / BME280, battery ADC)
- Use ArduinoJson for payload building
- Device Shadow support for remote config
- Deep sleep between publishes for battery operation
- OTA firmware updates via AWS IoT Jobs
