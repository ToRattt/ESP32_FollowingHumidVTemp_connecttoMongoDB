#include <Arduino.h>
#include "dht22.h"
#include "wifi_config.h" // Sử dụng file mới cập nhật
#include "mqtt_config.h"

unsigned long previousMillis = 0;
const long interval = 5000;

void setup() {
  Serial.begin(115200);

  // 1. Khởi động cảm biến
  dht22_init();

  // 2. Setup WiFi (Tự động kết nối hoặc mở AP)
  wifi_setup(); 

  // 3. Setup MQTT
  setup_mqtt();
}

void loop() {
  // QUAN TRỌNG: Luôn gọi hàm này để Web Server hoạt động nếu đang ở chế độ AP
  wifi_loop();

  // Chỉ chạy logic MQTT khi ĐÃ CÓ MẠNG
  if (wifi_is_connected()) {
      
      // Duy trì MQTT
      loop_mqtt();

      // Timer gửi dữ liệu
      unsigned long currentMillis = millis();
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;

        float t, h;
        if (dht22_read(t, h)) {
          mqtt_publish_sensor(t, h);
        } else {
          Serial.println("Lỗi đọc cảm biến DHT!");
        }
      }
  } else {
      // Nếu chưa có mạng (đang ở chế độ AP config)
      // Bạn có thể chớp tắt đèn LED ở đây để báo hiệu
  }
}