#include <ESP8266WiFi.h>
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
WiFiServer server (80);
#define TrigPin 0
#define EchoPin 2
long duration,cm;
String result;


long ping() { 
  digitalWrite(TrigPin, 0); 
  delayMicroseconds(10); 
  digitalWrite(TrigPin,1); 
  delayMicroseconds (10);
  digitalWrite(TrigPin, 0); 
  return pulseIn (EchoPin, 1);
}

void setup() {
  Serial.begin(115200); 
  Serial.println("8266+ultrasonic"); 
  pinMode (TrigPin, OUTPUT); 
  pinMode (EchoPin, INPUT);
  // Connect to WiFi network 
  Serial.println(); 
  Serial.print("Connecting to "); 
  Serial.println(ssid);
    
  WiFi.begin(ssid, password); 
  while (WiFi.status() != WL_CONNECTED)
  delay(500);
  Serial.print(".");
}

void loop() {
  // Check if a client has connected 
  WiFiClient client = server.available(); 
  if (!client) {
    return;
  }

  // Wait until the client sends some data 
  Serial.println("new client"); 
  while(!client.available()) {
    delay(1);
  }

  // Read the first line of the request 
  String request = client.readStringUntil('\r'); 
  Serial.println(request); 
  client.flush();

  result = "Distance ";
  duration = ping();
  cm = duration/58;
  result += cm;
  result += "(cm)";
  Serial.println(result);
  delay(100);
  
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
  client.println("<title>21115201，21115152 ultrasonic</title>");
  client.println("</head>");
  client.println("<body>");
  client.println("<br>");
  client.println("<img src=\"https://images.newtalk.tw/resize_action2/800/album/news/724/622eddac059bb.jpg\"width=250,height=200>");
  client.println("<br>");
  client.println("<table border=0>");
  client.println("<td>距離</td>");
  client.println("</tr>");
  client.println("<td>");
  client.print(cm);
  client.println(" cm</td>");
  client.println("</tr>");
  client.println("</table>");
  client.println("<br>");
  client.println("<電通三乙>");
  client.println("<br>"); 
  client.println("<21115201>");
  client.println("<br>");
  client.println("<龔全暘>");
  client.println("<br>");
  client.println("</body>");
  client.println("</html>");

  Serial.println("Client disonnected");
  Serial.println("");
}
