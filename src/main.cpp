#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

WebServer Server(80);
const int LED_PIN = 2;
int blinkRate = 500;

unsigned long previousMillis = 0;
bool ledState = false;

String Page()
{
  String html =
      "<!DOCTYPE html>"
      "<html>"
      "<head>"
      "<meta name='viewport' content='width=device-width, initial-scale=1'>"
      "<title>ESP32 LED Control</title>"
      "<style>"
      "body {font-family: Arial; text-align:center; background:#222; color:white;}"
      ".blinkDiv{height:40vh; width:50vw}"
      ".mainDiv, .wifiDiv{display:flex; flex-direction:column;}"
      "h1 {color:#00ff99;}"
      "input {padding:10px; font-size:16px;}"
      "li {list-style:none; padding:5px;}"
      "</style>"
      "</head>"
      "<body>"
      "<div class='mainDiv'>"
      "<div class='blinkDiv'>"
      "<h1>LED Blink Control</h1>"
      "<form action='/set'>"
      "<label>Blink rate (milliseconds):</label><br>"
      "<input type='number' name='rate' min='10' max='10000'>"
      "<br><br>"
      "<input type='submit' value='Set Rate'>"
      "</form>"
      "<p>Current rate: ";
      html+="</div>";

  html += String(blinkRate);
  html += " ms</p>";

  int networks = WiFi.scanNetworks();
  html+="<div class='wifiDiv'>";
  html += "<h1>Connected Wi-Fi Networks</h1>"
          "<ul>";
  if (networks == 0)
  {
    Serial.println("No networks found.");
  }
  else
  {
    Serial.print(networks);
    Serial.println(" networks found:");
    for (int i = 0; i < networks; i++)
    {
      html += "<li>";
      html += (i + 1);
      html += (": ");
      html += (WiFi.SSID(i));
      html += (" (");
      html += (WiFi.RSSI(i));
      html += (" dBm)");
      html += ((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " [Open]" : " [Secured]");
      delay(10);
      html += "</li>";
    }
  }
  html +=
      "</ul>"
      "</div>"
      "</div>"
      "</body>"
      "</html>";
  return html;
}
void handleRoot()
{
  Server.send(200, "text/html", Page());
}
void handleSet()
{
  if (Server.hasArg("rate"))
  {
    blinkRate = Server.arg("rate").toInt();

    Serial.print("New blink rate: ");
    Serial.println(blinkRate);
  }
  Server.sendHeader("Location", "/");
  Server.send(303);
}
void setup()
{

  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Server.on("/", handleRoot);
  Server.on("/set", handleSet);
  WiFi.status();
  WiFi.begin(SSID, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());
  Server.begin();
}

void loop()
{
  Server.handleClient();
  {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= blinkRate)
    {
      previousMillis = currentMillis;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
}
