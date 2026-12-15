#include <WiFi.h>
#include <TridentTD_LineNotify.h>

const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

const int ldrPin = 32;
const String LINE_TOKEN = "YOUR_LINE_NOTIFY_TOKEN";

const char* host = "script.google.com";
const int httpsPort = 443;


void setup() {
  Serial.begin(115200);
  delay(500);

  delay(500);
  WiFi.begin(ssid, password);
  Serial.println("");

  pinMode(ON_Board_LED,OUTPUT);
  digitalWrite(ON_Board_LED, HIGH);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    digitalWrite(ON_Board_LED, LOW);
    delay(250);
    digitalWrite(ON_Board_LED, HIGH);
    delay(250);
  }
  digitalWrite(ON_Board_LED, HIGH);
  Serial.println("");
  Serial.print("Successfully connected to : ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println();
  client.setInsecure();
}

void loop() {
  
}
