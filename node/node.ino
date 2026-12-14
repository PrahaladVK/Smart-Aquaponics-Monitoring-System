// NodeMCU (ESP8266): joins Wi-Fi, reads the JSON lines the Uno sends over
// serial, and shows the latest values on a web page at http://<its IP>/.
// Copy secrets.example.h to secrets.h and put your Wi-Fi details in it.

#include <ArduinoJson.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>

#include "secrets.h"

const unsigned int PAGE_REFRESH_SECONDS = 3;

ESP8266WebServer server(80);

bool hasReading = false;
float ph = 0;
bool hasTemperature = false;
float temperatureC = 0;
int moisture = 0;

void setup() {
  Serial.begin(9600);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  if (Serial.available()) {
    readSensorLine(Serial.readStringUntil('\n'));
  }
  server.handleClient();
}

void readSensorLine(const String &line) {
  JsonDocument reading;
  DeserializationError error = deserializeJson(reading, line);
  if (error || !reading["ph"].is<float>() || !reading["moisture"].is<int>()) {
    return;  // partial line or noise on the serial line
  }

  ph = reading["ph"];
  hasTemperature = reading["temp"].is<float>();
  temperatureC = hasTemperature ? reading["temp"].as<float>() : 0;
  moisture = reading["moisture"];
  hasReading = true;
}

String row(const char *name, const String &value, const char *unit) {
  return String("<tr><td>") + name + "</td><td>" + value + "</td><td>" + unit + "</td></tr>";
}

void handleRoot() {
  String waiting = "waiting...";
  String phText = hasReading ? String(ph, 2) : waiting;
  String temperatureText = !hasReading      ? waiting
                           : hasTemperature ? String(temperatureC, 1)
                                            : String("sensor not connected");
  String moistureText = hasReading ? String(moisture) : waiting;

  String page;
  page.reserve(1200);
  page += "<!DOCTYPE html><html><head><meta charset=\"utf-8\">";
  page += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  page += "<meta http-equiv=\"refresh\" content=\"" + String(PAGE_REFRESH_SECONDS) + "\">";
  page += "<title>Smart Aquaponics Monitoring</title><style>";
  page += "body{font-family:sans-serif;text-align:center;margin:1em}";
  page += "table{border-collapse:collapse;margin:2em auto;width:100%;max-width:900px}";
  page += "table{font-size:x-large}";
  page += "th{background:green;color:white}";
  page += "th,td{border:4px groove rgb(255,0,0);padding:1em}";
  page += "</style></head><body><h1>Smart Aquaponics Monitoring using IoT</h1><table>";
  page += "<tr><th>Parameter</th><th>Value</th><th>Unit</th></tr>";
  page += row("pH", phText, "-");
  page += row("Water temperature", temperatureText, "&deg;C");
  page += row("Soil moisture", moistureText, "%");
  page += "</table></body></html>";

  server.send(200, "text/html", page);
}
