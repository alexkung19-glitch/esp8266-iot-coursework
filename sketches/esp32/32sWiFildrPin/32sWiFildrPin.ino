#include <WiFi.h>
#include <TridentTD_LineNotify.h>
// WiFi 網絡參數
const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

// 光敏電阻引腳
const int ldrPin = 32;

// Line Notify Token
const String LINE_TOKEN = "YOUR_LINE_NOTIFY_TOKEN"; // Line Notify權杖

NetworkClientSecure client;
void setup() {
  // 初始化串口，用於輸出結果
  Serial.begin(115200);

  // 初始化模擬輸入引腳
  pinMode(ldrPin, INPUT);

  // 連接到WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Connected to WiFi");
  LINE.setToken(LINE_TOKEN);
}

void loop() {
  // 讀取光敏電阻的數值
  int ldrValue = analogRead(ldrPin);

  // 設定一個閾值來判斷是否有東西遮擋
  int threshold = 1000; // 根據實際情況調整這個值
  
  // 如果光敏電阻的讀數小於閾值，則表示有遮擋
  if (ldrValue < threshold) {
    Serial.println("未取用"); // 有遮擋，顯示「未取用」
    LINE.notify("\n""未取用");
  } else {
    Serial.println("取用"); // 沒有遮擋，顯示「取用」
    LINE.notify("\n""取用");
  }

  // 每秒讀取一次
  delay(1000);
}
