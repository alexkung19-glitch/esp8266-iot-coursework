#include "WiFiClient.h"
#include <TridentTD_LineNotify.h>
#include <NTPClient.h>
#include "WiFiUdp.h"

// WiFi 網絡參數
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// 光敏電阻引腳
const int ldrPin = 32;

// Line Notify Token
const String LINE_TOKEN = "YOUR_LINE_NOTIFY_TOKEN"; // Line Notify權杖

// 使用時間設置 (24小時制)
const int useHours[] = {8, 12, 18};  // 使用時間小時
const int useMinutes[] = {0, 0, 0};  // 使用時間分鐘

WiFiClient client;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 8 * 3600, 60000); // 設置為 UTC+8

bool isInUse = false;
unsigned long startUseTime = 0;
unsigned long lastNotificationTime = 0;
bool notifiedForCurrentPeriod = false;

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

  // 啟動 NTP 客戶端
  timeClient.begin();

  LINE.setToken(LINE_TOKEN);
}

void loop() {
  // 更新時間
  timeClient.update();

  int currentHour = timeClient.getHours();
  int currentMinute = timeClient.getMinutes();
  Serial.printf("Current Time: %02d:%02d\n", currentHour, currentMinute);

  // 讀取光敏電阻的數值
  int ldrValue = analogRead(ldrPin);

  // 設定一個閾值來判斷是否有東西遮擋
  int threshold = 1000; // 根據實際情況調整這個值

  // 確認當前時間是否在設定的使用時間內
  bool isUseTime = false;
  for (int i = 0; i < 3; i++) {
    if (currentHour == useHours[i] && currentMinute == useMinutes[i]) {
      isUseTime = true;
      break;
    }
  }

  // 判斷是否取用
  if (ldrValue < threshold) {
    if (!isInUse) {
      // 開始使用
      startUseTime = millis();
      isInUse = true;
      Serial.println("取用開始");
    }
  } else {
    if (isInUse) {
      // 停止使用
      unsigned long useDuration = millis() - startUseTime;
      isInUse = false;
      if (useDuration < 30000) { // 使用時間少於30秒
        Serial.println("未正常取用");
        LINE.notify("\n""未正常取用");
      } else {
        Serial.println("取用結束");
      }
    }
  }

  // 處理通知邏輯
  if (isUseTime && !isInUse && !notifiedForCurrentPeriod) {
    unsigned long currentTime = millis();
    if (currentTime - lastNotificationTime >= 300000) { // 每5分鐘發送一次
      Serial.println("時間到了，未取用");
      LINE.notify("\n""時間到了，未取用");
      lastNotificationTime = currentTime;
    }
  } else if (isInUse) {
    notifiedForCurrentPeriod = false; // 重置通知狀態
  } else if (!isUseTime) {
    notifiedForCurrentPeriod = true; // 標記此時間段已通知
  }

  // 每秒讀取一次
  delay(1000);
}
