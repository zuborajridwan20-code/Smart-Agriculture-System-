#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define SOIL_PIN A0
#define RAIN_PIN A1
#define RELAY_PIN 7

const bool RELAY_ACTIVE_LOW = true;
const int MOISTURE_THRESHOLD = 40;

LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial espSerial(11, 10); // RX=D11, TX=D10 (via 1k/2k divider)
DHT dht(DHTPIN, DHTTYPE);

void setPump(bool on) {
  if (RELAY_ACTIVE_LOW) digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  else digitalWrite(RELAY_PIN, on ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
  dht.begin();
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);
  lcd.init();
  lcd.backlight();
}

void loop() {
  float hum = dht.readHumidity();
  float temp = dht.readTemperature();
  int soilRaw = analogRead(SOIL_PIN);
  int rainRaw = analogRead(RAIN_PIN);

  int moisturePct = constrain(map(soilRaw, 1023, 300, 0, 100), 0, 100);
  bool isRaining = (rainRaw < 600);
  bool pumpOn = (!isRaining && moisturePct < MOISTURE_THRESHOLD);
  setPump(pumpOn);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print(isnan(temp) ? 0 : (int)temp);
  lcd.print("C H:"); lcd.print(isnan(hum) ? 0 : (int)hum); lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("M:"); lcd.print(moisturePct);
  lcd.print("% P:"); lcd.print(pumpOn ? "ON" : "OFF");

  String payload = String("{\"temp\":") + (isnan(temp) ? 0 : temp) +
                   ",\"hum\":" + (isnan(hum) ? 0 : hum) +
                   ",\"moisture\":" + moisturePct +
                   ",\"rain\":" + (isRaining ? 1 : 0) +
                   ",\"pump\":" + (pumpOn ? 1 : 0) + "}";
  espSerial.println(payload);
  Serial.println(payload);
  delay(5000);
}
