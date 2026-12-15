const int ledPin = D1;  // 將LED連接到ESP8266的D1引腳

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  breatheEffect(ledPin, 1000);  // 控制呼吸燈效果，第二個參數是動畫週期時間
}

void breatheEffect(int pin, int period) {
  int breatheTime = period / 2;
  int fadeTime = breatheTime / 2;
  
  for (int i = 0; i <= 1023; i++) {
    analogWrite(pin, i);
    delayMicroseconds(fadeTime);
  }
  
  for (int i = 1023; i >= 0; i--) {
    analogWrite(pin, i);
    delayMicroseconds(fadeTime);
  }
  
  delay(breatheTime);
}


