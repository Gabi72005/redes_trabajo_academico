#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID   "Galaxy-g"
#define WIFI_PASS   "Gabriel456"
#define MQTT_BROKER "broker.emqx.io"
#define MQTT_PORT   1883
#define MQTT_TOPIC  "pabloygabri/data"
#define MQTT_CLIENT "el-receptor-pabloygabri"
#define BAUD_RS232  9600
#define RX2_PIN     16
#define TX2_PIN     17

WiFiClient   wifiClient;
PubSubClient mqttClient(wifiClient);

void connectWiFi() {
  Serial.print("WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(" OK  " + WiFi.localIP().toString());
}

void connectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("MQTT...");
    if (mqttClient.connect(MQTT_CLIENT)) {
      Serial.println("OK");
    } else {
      Serial.println("ERROR rc=" + String(mqttClient.state()));
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  Serial2.begin(BAUD_RS232, SERIAL_8N1, RX2_PIN, TX2_PIN);
  connectWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  connectMQTT();
}

void loop() {
  if (!mqttClient.connected()) connectMQTT();
  mqttClient.loop();
  if (!Serial2.available()) return;

  String trama = Serial2.readStringUntil('\n');
  trama.trim();
  if (trama.length() == 0) return;

  int c1 = trama.indexOf(',');
  int c2 = (c1 >= 0) ? trama.indexOf(',', c1 + 1) : -1;
  if (c1 < 0 || c2 < 0) { Serial.println("Malformada: " + trama); return; }

  int nivel   = trama.substring(0, c1).toInt();
  int boton   = trama.substring(c1 + 1, c2).toInt();
  int valvula = trama.substring(c2 + 1).toInt();

  if (nivel < 0 || nivel > 100 || (boton != 0 && boton != 1) || (valvula != 0 && valvula != 1)) {
    Serial.println("Valores invalidos: " + trama);
    return;
  }

  String payload = "{\"nivel\":"   + String(nivel)   +
                   ",\"boton\":"   + String(boton)   +
                   ",\"valvula\":" + String(valvula) + "}";

  bool ok = mqttClient.publish(MQTT_TOPIC, payload.c_str());
  Serial.println(String(ok ? "OK  " : "ERR ") + payload);
}
