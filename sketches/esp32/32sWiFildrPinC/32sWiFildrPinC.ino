#include <Arduino.h>

// 定義引腳
const int ldrPin = 32; // 光敏電阻輸入
const int ledPin = 2;  // LED輸出

// 計時器變數
unsigned long timer1 = 0;
unsigned long timer2 = 0;
const unsigned long timer1Duration = 60000; // 計時器1持續1分鐘
const unsigned long timer2Duration = 30000; // 計時器2持續30秒
const unsigned long errorMessageInterval = 5000; // 錯誤訊息間隔5秒

// 狀態變數
bool timer1Active = true;
bool timer2Active = false;
bool errorActive = false;

void setup() {
  Serial.begin(115200);
  pinMode(ldrPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
}

void loop() {
  unsigned long currentTime = millis();

  // 計時器1邏輯
  if (timer1Active) {
    if (currentTime - timer1 >= timer1Duration) {
      timer1Active = false;
      digitalWrite(ledPin, HIGH); // 點亮LED
      timer2 = currentTime;       // 開始計時器2
      timer2Active = true;
      Serial.println("LED點亮，計時器2開始計時");
    } else {
      if (analogRead(ldrPin) > 500) { // 光敏電阻偵測到光線
        if (!errorActive || currentTime - timer1 >= errorMessageInterval) {
          Serial.println("錯誤：光線偵測到");
          errorActive = true;
          timer1 = currentTime;
        }
      } else {
        errorActive = false;
      }
    }
  }

  // 計時器2邏輯
  if (timer2Active) {
    if (currentTime - timer2 >= timer2Duration) {
      Serial.println("提示：未偵測到光線");
      timer2Active = false;
      digitalWrite(ledPin, LOW); // 關閉LED
      timer1 = currentTime; // 重置計時器1
      timer1Active = true;
    } else if (analogRead(ldrPin) > 500) { // 光敏電阻偵測到光線
      timer2 = 0; // 重置計時器2
      while (analogRead(ldrPin) > 500); // 等待光線被遮蔽
      Serial.println("成功：光線被遮蔽");
      timer2Active = false;
      digitalWrite(ledPin, LOW); // 關閉LED
      timer1 = currentTime; // 重置計時器1
      timer1Active = true;
    }
  }
}
