#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 8
#define DHTTYPE DHT11
#define RELAY_PIN 7

const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32Client")) {
      client.subscribe("hidroponik/pompa");
    } else {
      delay(5000);
    }
  }
}

void callback(char* topic, byte* message, unsigned int length) {
  String msg = "";
  for (int i = 0; i < length; i++) msg += (char)message[i];
  if (String(topic) == "hidroponik/pompa") {
    if (msg == "ON") digitalWrite(RELAY_PIN, HIGH);
    else digitalWrite(RELAY_PIN, LOW);
  }
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
  dht.begin();
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
  float suhu = dht.readTemperature();
  float hum = dht.readHumidity();

  String payload = "{"suhu": " + String(suhu) + ", "humidity": " + String(hum) + "}";
  client.publish("hidroponik/data", payload.c_str());
  delay(3000);
}
