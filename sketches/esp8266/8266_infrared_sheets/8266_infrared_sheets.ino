#include "TRIGGER_WIFI.h"
#include "TRIGGER_GOOGLESHEETS.h"
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <TridentTD_LineNotify.h>
#define LINE_TOKEN "YOUR_LINE_NOTIFY_TOKEN"
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
char column_name_in_sheets[][20] = {"value1"};

String Sheets_GAS_ID = "YOUR_GOOGLE_APPS_SCRIPT_ID";
int No_of_Parameters = 3;
int isObstaclePin = 16;
int isObstacle = HIGH;
float infrared;

void setup() {
  Serial.begin(115200);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(100);
    Serial.println(".");
  }
  LINE.setToken(LINE_TOKEN);
  Google_Sheets_Init(column_name_in_sheets, Sheets_GAS_ID, No_of_Parameters );
  pinMode(isObstaclePin, INPUT);
}

void loop() {
  isObstacle = digitalRead(isObstaclePin);
  if (isObstacle == LOW)
  {
    infrared=1;
    Serial.println("OBSTACLE!!,OBSTACLE!!");
  }
  else
  {
    infrared=0;
    Serial.println("clear");
  }
  delay(200);
  LINE.notify(String(infrared));
  Data_to_Sheets(No_of_Parameters,infrared);
  delay(1000);
}

