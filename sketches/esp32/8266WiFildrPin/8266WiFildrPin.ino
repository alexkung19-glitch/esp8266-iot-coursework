#include <WiFi.h>
#include <WiFiClientSecure.h>
const char* ssid= "YOUR_WIFI_SSID";
const char* password= "YOUR_WIFI_PASSWORD";
const int ldrPin = 32;
WiFiServer server(80);

void setup () {
  Serial.begin(115200);
  pinMode(ldrPin, INPUT);

  Serial.println();
  Serial.print("Connecting to");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  server.begin();
  Serial.println("Server started");

  Serial.print("Use this URL to connect: ");
  Serial.print("http://");
  Serial.print(WiFi.localIP());
  Serial.print("/");
}

void loop() {
  WiFiClient client = server.available();
  if (!client) {
    return;
  }

  Serial.println("new client");
  while(!client.available()){
    delay(1);
  }

  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();

  int ldrValue = analogRead(ldrPin);
  Serial.println(ldrPin);
  delay(100);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");
  client.println("<!DOCTYPE HTML>");
  client.println("html");
  client.println("head");
  client.println("<meta charset=utf-8>");
  client.println("</meta>");
  client.println("Meta http-equiv=\"Refresh\"content=20");
  client.println("</meta>");
  client.println("<title>ESP8266+VR</title>");
  client.println("/head");
  client.println("body");
  client.println("<br>");
  client.println("<img src=\"https://images.newtalk.tw/resize_action2/800/album/news/724/622eddac059bb.jpg\"width=250;height=200>");
  client.println("<br>");
  client.println(ldrPin);
  client.println("<br>");
  client.println("<電通三乙>");
  client.println("<br>");
  client.println("<21115201>");
  client.println("<br>");
  client.println("<龔全暘>");
  client.println("<br>");
  client.println("</html>");

  Serial.println("Client disonnected");
  Serial.println("");
}
