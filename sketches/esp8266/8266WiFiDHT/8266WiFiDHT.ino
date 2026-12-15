#include <ESP8266WiFi.h>
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
WiFiServer server (80);
#include "DHT.h"
#define DHTPIN 2
DHT dht (DHTPIN, DHT11);
void setup() { 
  Serial.begin(115200); 
  dht.begin(); 
  pinMode (DHTPIN,INPUT);
  
  // Connect to WiFi network 
Serial.println(); 
Serial.print("Connecting to :"); 
Serial.println(ssid);
WiFi.begin(ssid, password); 
while (WiFi.status() != WL_CONNECTED) { 
  delay(500); 
  Serial.print(".");
}

Serial.println(""); 
Serial.println("WiFi connected");

// Start the server 
server.begin(); 
Serial.println("Server started");

// Print the IP address 
Serial.print("Use this URL to connect: ") ;
Serial.print("http://"); 
Serial.print(WiFi.localIP()); 
Serial.println("/");
}

void loop() {

// Check if a client has connected 
WiFiClient client = server.available();
if (!client) { 
  return;
}

// Wait until the client sends some data 
Serial.println("new client"); 
while(!client.available()){
  delay(1);
}

// Read the first line of the request
String request = client.readStringUntil('\r');
Serial.println(request);
client.flush();

float h = dht.readHumidity();
float t = dht.readTemperature();
float f = dht.readTemperature(true);
delay(1000);
Serial.print("濕度:");
Serial.print(h);
Serial.print("%");
Serial.print("攝氏:");
Serial.print(t);
Serial.print("°C ");
Serial.print("華氏:");
Serial.print(f);
Serial.println("°F ");

// Return the response
client.println("HTTP/1.1 200 OK");
client.println("Content-Type: text/html");
client.println(""); // do not forget this one
client.println("<!DOCTYPE HTML>");
client.println("<html>");
client.println("<head>");
client.println("<meta charset=utf-8>");
client.println("</meta>");
client.println("<Meta http-equiv=\"Refresh\"content=5>");
client.println("</meta>");
client.println("<title>ESP8266 DHT</title>");
client.println("</head>");
client.println("<body>");
client.println("<br>");
client.println("<img src=\"https://images.newtalk.tw/resize_action2/800/album/news/724/622eddac059bb.jpg\"width=250;height=200>");
client.println("<br>");
client.println("<table border=1>") ;
client.println ("<tr>") ;
client.println("<td>Humidity:</td>");
client.println("<td>Temperature:</td>");
client.println("<td>Fahrenheit:</td>");
client.println("</tr>");
client.println("<tr>");
client.println ("<td>") ;
client.print(f);
client.println ("°F</td>") ;
client.println("<td>");
client.print(t);
client.println ("°C</td>") ;
client.println("<td>");
client.print(h);
client.println("%</td>"); 
client.println("</tr>");
client.println("</table>");
client.println("<br>");
client.println("<電通三乙、電通三甲>");
client.println("<br>");
client.println("<21115201，21115152>");
client.println("<br>");
client.println("<龔全暘、曾世樺>");
client.println("<br>"); 
client.println("</body>");
client.println("</html>");
Serial.println("Client disonnected");
Serial.println("");
}
