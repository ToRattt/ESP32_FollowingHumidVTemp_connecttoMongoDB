#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

#include <Arduino.h>

// Hàm khởi tạo (đọc preferences, thử kết nối, hoặc mở AP)
void wifi_setup();

// Hàm duy trì web server (cần gọi trong loop)
void wifi_loop();

// Kiểm tra xem đã có mạng chưa để main biết đường gửi MQTT
bool wifi_is_connected();

#endif