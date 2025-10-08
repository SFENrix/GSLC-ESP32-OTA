#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

const char *ssid = "CIEEE";
const char *password = "FENRIRGIMANK";

void setup()
{
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  ArduinoOTA.setHostname("ESP32-OTA");
  ArduinoOTA.setPassword("admin");

  ArduinoOTA.onStart([]()
                     { Serial.println("OTA Update Starting..."); });

  ArduinoOTA.onEnd([]()
                   { Serial.println("\nOTA Update Complete!"); });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total)
                        { Serial.printf("Progress: %u%%\r", (progress / (total / 100))); });

  ArduinoOTA.onError([](ota_error_t error)
                     { Serial.printf("Error[%u]: ", error); });

  ArduinoOTA.begin();
  Serial.println("OTA Ready!");
}

void loop()
{
  ArduinoOTA.handle(); // IMPORTANT: Must call this in loop!

  // Your regular code here
  delay(10);
}