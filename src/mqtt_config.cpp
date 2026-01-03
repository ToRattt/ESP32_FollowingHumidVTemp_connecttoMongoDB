#include "mqtt_config.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h> // Cần cài thư viện này

// Cấu hình Broker (Dùng server test công cộng)
const char* mqtt_server = "test.mosquitto.org";
const int mqtt_port = 1883;
// Topic: biomed/{Mã sinh viên/Tên bạn}/dht22
const char* mqtt_topic = "biomed/esp32_01/sensor_data"; 
const char* client_id = "ESP32_Hien_01";

WiFiClient espClient;
PubSubClient client(espClient);

void reconnect() {
  // Lặp đến khi kết nối được
  while (!client.connected()) {
    Serial.print("Dang ket noi MQTT...");
    if (client.connect(client_id)) {
      Serial.println("Thanh cong!");
    } else {
      Serial.print("Loi, rc=");
      Serial.print(client.state());
      Serial.println(" thu lai sau 5s");
      delay(5000);
    }
  }
}

void setup_mqtt() {
  client.setServer(mqtt_server, mqtt_port);
}

void loop_mqtt() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}

void mqtt_publish_sensor(float temp, float hum) {
  // Dùng ArduinoJson để đóng gói dữ liệu chuẩn
  StaticJsonDocument<200> doc;
  doc["device_id"] = client_id;
  doc["temp"] = temp;
  doc["humidity"] = hum;
  // doc["heart_rate"] = ... (Sau này thêm vào đây)

  char buffer[512];
  serializeJson(doc, buffer);

  if (client.publish(mqtt_topic, buffer)) {
    Serial.println("MQTT Gui: " + String(buffer));
  } else {
    Serial.println("MQTT Gui that bai!");
  }
}