#include <WiFi.h>
#include <PubSubClient.h>

#define PIR_PIN 13
#define BUZZER_PIN 12
#define GREEN_LED 14
#define RED_LED 27

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

// Unique topics (dono jagah same rakhna h)
const char* topic_motion = "smart_sec_9988/motion";
const char* topic_result = "smart_sec_9988/result";

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastTrigger = 0;

void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (int i = 0; i < length; i++) msg += (char)payload[i];

  if (msg == "AUTH") {
    Serial.println("Face Matched! Authorized Entry.");
    digitalWrite(GREEN_LED, HIGH);
    delay(3000);
    digitalWrite(GREEN_LED, LOW);
  } 
  else if (msg == "ALERT") {
    Serial.println("UNKNOWN PERSON! Triggering Alarm!");
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER_PIN, 1000);
    delay(3000);
    noTone(BUZZER_PIN);
    digitalWrite(RED_LED, LOW);
  }
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32Sec-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      client.subscribe(topic_result);
      Serial.println("Connected to Server! System Ready.");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  if (digitalRead(PIR_PIN) == HIGH && millis() - lastTrigger > 8000) {
    lastTrigger = millis();
    Serial.println("\nMotion Detected! Asking Laptop Camera to scan...");
    client.publish(topic_motion, "MOTION");
  }
}
