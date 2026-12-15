#include <ESP8266WiFi.h>
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
int ledPin = 14;
int ledPin2 = 16;
int ledPin3 = 6;
WiFiServer server(80);

void setup () {
  Serial.begin(115200);
  pinMode (ledPin,OUTPUT);
  pinMode (ledPin2,OUTPUT);
  pinMode (ledPin3,OUTPUT);
  digitalWrite (ledPin, 0);
  digitalWrite (ledPin2, 0);
  digitalWrite (ledPin3, 0);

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
  Serial.println("Server Started");

  Serial.print("Use this URL to connect: ");
  Serial.print("http://");
  Serial.print(WiFi.localIP());
  Serial.println("/");
}

void loop() {
  WiFiClient client = server.available();
  if (!client) {
    return;
  }

  Serial.println("new client");
  while (!client.available()) {
    delay(1);
  }

  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();

  if (request.indexOf("/LED1=ON") != -1) {
    digitalWrite(ledPin, 1);
  }
  if (request.indexOf("/LED1=OFF") != -1) {
    digitalWrite(ledPin, 0);
  }
  if (request.indexOf("/LED2=ON") != -1) {
    digitalWrite(ledPin2, 1);
  }
  if (request.indexOf("/LED2=OFF") != -1) {
    digitalWrite(ledPin2, 0);
  }
  if (request.indexOf("/LED3=ON") != -1) {
    digitalWrite(ledPin, 1);
  }
  if (request.indexOf("/LED3=OFF") != -1) {
    digitalWrite(ledPin, 0);
  }
  client.println("HTTP/1.1 200 OK");
  client.println("Content-type: text/html");
  client.println("");
  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println("<meta charset=utf-8>");


  client.print("Led pin is now:");
  if(request.indexOf("/LED1=ON") != -1) {
    client.print("LED1 On");
  }
  else if(request.indexOf("/LED1=OFF") != -1) {
    client.print("LED1 Off");
  }
  else if(request.indexOf("/LED2=ON") != -1) {
    client.print("LED2 On");
  }
  else if(request.indexOf("/LED2=OFF") != -1) {
    client.print("LED2 Off");
  }
  else if(request.indexOf("/LED3=ON") != -1) {
    client.print("LED3 On");
  }
  else if(request.indexOf("/LED3=OFF") != -1) {
    client.print("LED3 Off");
  }
  else {client.print(" ");}

  client.println("<br><br>");
  client.println("<a href=\"/LED1=ON\"\"><button>Turn On </button></a>");
  client.println("<a href=\"/LED2=ON\"\"><button>Turn On </button></a>");
  client.println("<a href=\"/LED3=ON\"\"><button>Turn On </button></a><br />");
  client.println("<br>");
  client.println("<a href=\"/LED1=OFF\"\"><button>Turn Off </button></a>");
  client.println("<a href=\"/LED2=OFF\"\"><button>Turn Off </button></a>");
  client.println("<a href=\"/LED3=OFF\"\"><button>Turn Off </button></a><br />");
  client.println("<br>");
  client.println("<img src=\"https://images.newtalk.tw/resize_action2/800/album/news/724/622eddac059bb.jpg\"width=250;height=200>");
  client.println("<br>");
  client.println("<電通三乙、電通三甲>");
  client.println("<br>");
  client.println("<21115201，21115152>");
  client.println("<br>");
  client.println("<龔全暘、曾世樺>");
  client.println("<br>");
  client.println("</html>");

  delay(1);
  Serial.println("Client disonnected");
  Serial.println("");
}
  

