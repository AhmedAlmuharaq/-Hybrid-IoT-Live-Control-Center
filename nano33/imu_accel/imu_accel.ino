#include <Arduino_LSM6DS3.h>
#include <WiFiNINA.h>
#include <PubSubClient.h>

// --- WiFi config ----
const char* ssid     = "ahmed";
const char* password = "77770000";

// --- MQTT config ----
const char* mqtt_server = "192.168.11.223";  // 

WiFiClient wifiClient;
PubSubClient client(wifiClient);

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("Nano33Client")) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // ---- IMU Start ----
  if (!IMU.begin()) {
    Serial.println("IMU initialization failed!");
    while (1);
  }
  Serial.println("IMU OK. Starting WiFi...");

  // ---- WiFi Start ----
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // ---- MQTT Start ----
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected())
    reconnectMQTT();
  client.loop();

  float x, y, z;

  if (IMU.accelerationAvailable()) {
    IMU.readAcceleration(x, y, z);

    // Convert numbers to strings
    char buffer[100];
    sprintf(buffer, "{\"x\": %.2f, \"y\": %.2f, \"z\": %.2f}", x, y, z);

    client.publish("nano33/accel", buffer);

    Serial.println(buffer);
  }

  delay(500);
}
