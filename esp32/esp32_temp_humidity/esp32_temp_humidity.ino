#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ================== PINS ==================
#define DHTPIN 4
#define DHTTYPE DHT22

#define FAN_PIN   18
#define LED_PIN   2
#define ALARM_PIN 15

#define PIR_PIN   5
#define RAIN_PIN  19   // Flood (Digital out)

// Ultrasonic (HC-SR04)
#define ULTRA_TRIG_PIN 23
#define ULTRA_ECHO_PIN 22

// Servo on GPIO21 (ESP32 core 3.x LEDC API)
#define SERVO_PIN     21
#define SERVO_FREQ    50
#define SERVO_RES     16
#define SERVO_MIN_US  500
#define SERVO_MAX_US  2400

// ================== WIFI / MQTT ==================
const char* ssid = "ahmed";
const char* password = "77770000";

const char* mqtt_server = "192.168.11.223";  // hotspot IP

WiFiClient espClient;
PubSubClient client(espClient);

DHT dht(DHTPIN, DHTTYPE);

// ================== SERVO HELPERS (Core 3.x) ==================
static uint32_t usToDuty(uint32_t us) {
  const uint32_t periodUs = 1000000UL / SERVO_FREQ;     // 20000us at 50Hz
  const uint32_t maxDuty  = (1UL << SERVO_RES) - 1UL;   // 65535 for 16-bit
  return (us * maxDuty) / periodUs;
}

static void servoWriteAngle(int angle) {
  if (angle < 0) angle = 0;
  if (angle > 180) angle = 180;

  uint32_t us = SERVO_MIN_US +
                (uint32_t)((SERVO_MAX_US - SERVO_MIN_US) * (angle / 180.0f));

  // ESP32 core 3.x: ledcWrite takes PIN (not channel)
  ledcWrite(SERVO_PIN, usToDuty(us));
}

static void setDoorOpen(bool openDoor) {
  if (openDoor) {
    servoWriteAngle(90);
    client.publish("esp32/door", "OPEN");
    Serial.println("DOOR OPEN");
  } else {
    servoWriteAngle(0);
    client.publish("esp32/door", "CLOSE");
    Serial.println("DOOR CLOSE");
  }
}

// ================== ULTRASONIC HELPERS ==================
static float readUltrasonicCM() {
  digitalWrite(ULTRA_TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(ULTRA_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRA_TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ULTRA_ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return NAN;

  float cm = (duration * 0.0343f) / 2.0f;
  return cm;
}

// ================== MQTT CALLBACK ==================
void callback(char* topic, byte* message, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)message[i];
  }
  msg.trim();

  String tpc = String(topic);

  // ---- DOOR SERVO CONTROL ----
  if (tpc == "act/door") {
    if (msg == "OPEN")  setDoorOpen(true);
    if (msg == "CLOSE") setDoorOpen(false);
    return;
  }

  // ---- FAN CONTROL ----
  if (tpc == "act/fan") {
    if (msg == "ON")  { digitalWrite(FAN_PIN, HIGH); Serial.println("Fan ON"); }
    if (msg == "OFF") { digitalWrite(FAN_PIN, LOW);  Serial.println("Fan OFF"); }
    return;
  }

  // ---- LED CONTROL ----
  if (tpc == "act/led") {
    if (msg == "ON")  { digitalWrite(LED_PIN, HIGH); Serial.println("LED ON"); }
    if (msg == "OFF") { digitalWrite(LED_PIN, LOW);  Serial.println("LED OFF"); }
    return;
  }

  // ---- PANIC ALARM CONTROL ----
  if (tpc == "act/alarm") {
    if (msg == "ON")  { digitalWrite(ALARM_PIN, HIGH); Serial.println("ALARM ON"); }
    if (msg == "OFF") { digitalWrite(ALARM_PIN, LOW);  Serial.println("ALARM OFF"); }
    return;
  }
  // ---- DOOR SERVO CONTROL (NEW) ----
if (String(topic) == "act/door") {
  if (msg == "OPEN") {
    servoWriteAngle(90);                 // open
    client.publish("esp32/door", "OPEN");  // status
    Serial.println("DOOR OPEN");
  } else if (msg == "CLOSE") {
    servoWriteAngle(0);                  // close
    client.publish("esp32/door", "CLOSE"); // status
    Serial.println("DOOR CLOSE");
  }
}

}

// ================== MQTT RECONNECT ==================
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("ESP32_Client")) {
      Serial.println("Connected!");

      client.subscribe("act/fan");
      client.subscribe("act/led");
      client.subscribe("act/alarm");
      client.subscribe("act/door");   

      // Publish door status at boot
      client.publish("esp32/door", "CLOSE");
    } else {
      Serial.print("Failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);

  // Outputs
  pinMode(FAN_PIN, OUTPUT);   digitalWrite(FAN_PIN, LOW);
  pinMode(LED_PIN, OUTPUT);   digitalWrite(LED_PIN, LOW);
  pinMode(ALARM_PIN, OUTPUT); digitalWrite(ALARM_PIN, LOW);

  // Inputs
  pinMode(PIR_PIN, INPUT_PULLDOWN);
  pinMode(RAIN_PIN, INPUT_PULLUP);

  // Ultrasonic pins
  pinMode(ULTRA_TRIG_PIN, OUTPUT);
  pinMode(ULTRA_ECHO_PIN, INPUT);
  digitalWrite(ULTRA_TRIG_PIN, LOW);

  // Servo PWM attach (ESP32 core 3.x)
  pinMode(SERVO_PIN, OUTPUT);
  if (!ledcAttach(SERVO_PIN, SERVO_FREQ, SERVO_RES)) {
    Serial.println("LEDC attach failed for SERVO_PIN!");
  }
  servoWriteAngle(0);

  // DHT
  dht.begin();
  delay(2000);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  // MQTT
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

// ================== LOOP ==================
void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop();

  // ---- DHT publish ----
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(t) && !isnan(h)) {
    client.publish("esp32/temp", String(t).c_str());
    client.publish("esp32/humidity", String(h).c_str());

    Serial.print("Temp: "); Serial.print(t);
    Serial.print("  Humidity: "); Serial.println(h);
  } else {
    Serial.println("Failed to read from DHT sensor!");
  }

  // ---- PIR publish ----
  int pirState = digitalRead(PIR_PIN);
  client.publish("esp32/pir", pirState ? "1" : "0");
  Serial.print("PIR: "); Serial.println(pirState);

  // ---- Flood publish (ACTIVE LOW ) ----
  int rainRaw = digitalRead(RAIN_PIN);
  int leakDetected = (rainRaw == LOW) ? 0 : 1;
  client.publish("esp32/flood", leakDetected ? "1" : "0");
  Serial.print("FLOOD: "); Serial.println(leakDetected);

  // ---- Ultrasonic publish ----
  float distanceCm = readUltrasonicCM();
  if (!isnan(distanceCm)) {
    client.publish("esp32/ultra_cm", String(distanceCm, 1).c_str());
    Serial.print("ULTRA cm: "); Serial.println(distanceCm, 1);
  } else {
    client.publish("esp32/ultra_cm", "nan");
    Serial.println("ULTRA cm: nan (timeout)");
  }

  delay(3000);
}
