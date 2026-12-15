#include <WiFi.h>

// WiFi 網絡參數
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// 光敏電阻引腳
const int ldrPin = 32;

void setup() {
  // 初始化串口
  Serial.begin(115200);
  
  // 連接到 WiFi 網絡
  Serial.print("Connecting to ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // 讀取光敏電阻值
  int ldrValue = analogRead(ldrPin);
  
  // 輸出光敏電阻值到串口
  Serial.print("LDR Value: ");
  Serial.println(ldrValue);
  
  // 延時 500 毫秒
  delay(500);
}
