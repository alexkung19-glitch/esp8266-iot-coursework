#include "TRIGGER_WIFI.h"
#include "TRIGGER_GOOGLESHEETS.h"
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <TridentTD_LineNotify.h>
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
char column_name_in_sheets[][20] = {"value1"};

String Sheets_GAS_ID = "YOUR_GOOGLE_APPS_SCRIPT_ID";
int No_of_Parameters = 3;

#define TrigPin 0
#define EchoPin 2
long duration,cm;
String result;

long ping() {
  digitalWrite(TrigPin,0);
  delayMicroseconds(10);
  digitalWrite(TrigPin,1);
  delayMicroseconds(10);
  digitalWrite(TrigPin,0);
  return pulseIn(EchoPin,1);
}

void setup() 
{
  Serial.begin(115200);
  Serial.println("8266+ultrasonic");
  pinMode(TrigPin,OUTPUT);
  pinMode(EchoPin,INPUT);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(100);
    Serial.println(".");
  }
  Google_Sheets_Init(column_name_in_sheets, Sheets_GAS_ID, No_of_Parameters );
}

void loop() 
{
  result = "Distance ";
  duration = ping();
  cm = duration/58;
  result += cm;
  result += "(cm)";
  Serial.println(result);
  delay(100);
  Serial.println("Client disonnected");
  Serial.println("");
  float x = cm;
  LINE.notify(String(x));
  Data_to_Sheets(No_of_Parameters, x);
  delay(1000);
}

