#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

SoftwareSerial unoSerial(D6, D5); // RX=D6, TX=D5

void setup() {
  Serial.begin(9600);
  unoSerial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void loop() {
  if (unoSerial.available()) {
    String line = unoSerial.readStringUntil('\n');
    line.trim();
    if (line.length() > 0) {
      Serial.println(line);
    }
  }
}
