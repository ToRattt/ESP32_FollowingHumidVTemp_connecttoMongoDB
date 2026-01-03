#ifndef MQTT_CONFIG_H
#define MQTT_CONFIG_H

#include <Arduino.h>

// Hàm thiết lập kết nối server
void setup_mqtt();

// Hàm duy trì kết nối (cần gọi trong loop)
void loop_mqtt();

// Hàm gửi dữ liệu (nhiệt độ, độ ẩm) lên server
void mqtt_publish_sensor(float temp, float hum);

#endif