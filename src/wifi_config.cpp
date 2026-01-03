#include "wifi_config.h"
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

static WebServer server(80);
static Preferences preferences;

static String ssid = "";
static String password = "";
static bool wifiConnected = false;

// Hàm nội bộ: Thử kết nối WiFi
static bool connectToWiFi(const char* ssid, const char* password) {
    WiFi.mode(WIFI_STA); // Quan trọng: Chuyển sang chế độ Station
    WiFi.begin(ssid, password);
    Serial.print("Dang ket noi WiFi: ");
    Serial.println(ssid);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    return WiFi.status() == WL_CONNECTED;
}

// Hàm nội bộ: Hiển thị giao diện Web
static void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta charset="UTF-8"> <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>WiFi Config</title>
    <style>
      body { font-family: Arial; display: flex; justify-content: center; align-items: center; height: 100vh; background: #f2f2f2; margin: 0; }
      .container { background: white; padding: 30px; border-radius: 10px; width: 300px; text-align: center; box-shadow: 0 4px 10px rgba(0,0,0,0.1); }
      input { width: 100%; padding: 10px; margin: 10px 0; box-sizing: border-box; }
      input[type="submit"] { background: #4CAF50; color: white; border: none; cursor: pointer; }
    </style>
  </head>
  <body>
    <div class="container">
      <h2>Cai Dat WiFi</h2>
      <form action="/save" method="POST">
        <input type="text" name="ssid" placeholder="Ten WiFi (SSID)" required>
        <input type="password" name="password" placeholder="Mat khau">
        <input type="submit" value="LUU & KET NOI">
      </form>
    </div>
  </body>
  </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

// Hàm nội bộ: Xử lý lưu và reset
static void handleSave() {
    if (server.hasArg("ssid") && server.hasArg("password")) {
        ssid = server.arg("ssid");
        password = server.arg("password");

        // Trim string để xóa khoảng trắng thừa
        ssid.trim();
        password.trim();

        preferences.begin("wifi", false);
        preferences.putString("ssid", ssid);
        preferences.putString("password", password);
        preferences.end();

        server.send(200, "text/html", "<h3>Da luu! ESP32 dang khoi dong lai...</h3>");
        Serial.println("Da luu WiFi moi. Khoi dong lai...");
        
        delay(2000);
        ESP.restart();
    } else {
        server.send(400, "text/plain", "Thieu thong tin!");
    }
}

// Hàm nội bộ: Mở AP Mode
static void startAPMode() {
    Serial.println("Ket noi that bai. Mo che do AP: ESP32_Config");
    WiFi.softAP("ESP32_Config", "12345678");
    
    server.on("/", handleRoot);
    server.on("/save", HTTP_POST, handleSave);
    server.begin();
}

// --- CÁC HÀM CHÍNH (Được khai báo trong .h) ---

void wifi_setup() {
    preferences.begin("wifi", false);
    ssid = preferences.getString("ssid", "");
    password = preferences.getString("password", "");
    preferences.end();

    if (ssid != "" && connectToWiFi(ssid.c_str(), password.c_str())) {
        wifiConnected = true;
        Serial.println("Ket noi WiFi THANH CONG!");
        Serial.print("IP: "); Serial.println(WiFi.localIP());
    } else {
        wifiConnected = false;
        startAPMode();
    }
}

void wifi_loop() {
    // Nếu chưa kết nối (đang ở mode AP), thì phải lắng nghe client cấu hình
    if (!wifiConnected) {
        server.handleClient();
    }
}

bool wifi_is_connected() {
    return wifiConnected;
}