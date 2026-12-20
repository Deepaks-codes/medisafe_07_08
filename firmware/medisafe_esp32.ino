/*
  MediSafe ESP32 sample firmware
  Sensors:
    DS18B20 DATA -> GPIO 4 (4.7k pull-up from DATA to 3.3V)
    DHT22 DATA   -> GPIO 15 (10k pull-up if using bare sensor)
    Active buzzer signal -> GPIO 18 (use a transistor driver if required)
    Warning LED -> GPIO 19 through 220 ohm resistor

  Serves JSON at http://ESP32-IP/api/reading
  Install libraries: OneWire, DallasTemperature, DHT sensor library (Adafruit)
*/
#include <WiFi.h>
#include <WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

#define ONE_WIRE_BUS 4
#define DHT_PIN 15
#define DHT_TYPE DHT22
#define BUZZER_PIN 18
#define LED_PIN 19

// Demonstration thresholds ONLY. Set according to the specific medicine's
// approved storage specification before any real-world deployment.
const float TEMP_MIN_C = 2.0;
const float TEMP_MAX_C = 8.0;
const float HUM_MIN = 30.0;
const float HUM_MAX = 60.0;

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

float temperatureC = NAN;
float humidityPct = NAN;
bool alarmState = false;
unsigned long lastSample = 0;

void addCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleReading() {
  addCors();
  String json = "{";
  json += "\"temperature\":" + String(temperatureC, 2) + ",";
  json += "\"humidity\":" + String(humidityPct, 1) + ",";
  json += "\"alarm\":" + String(alarmState ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void sampleSensors() {
  ds18b20.requestTemperatures();
  float t = ds18b20.getTempCByIndex(0);
  float h = dht.readHumidity();

  if (t > -100 && t < 100) temperatureC = t;
  if (!isnan(h) && h >= 0 && h <= 100) humidityPct = h;

  bool tempValid = !isnan(temperatureC);
  bool humValid = !isnan(humidityPct);
  alarmState = !tempValid || !humValid ||
    temperatureC < TEMP_MIN_C || temperatureC > TEMP_MAX_C ||
    humidityPct < HUM_MIN || humidityPct > HUM_MAX;

  digitalWrite(LED_PIN, alarmState ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, alarmState ? HIGH : LOW);

  Serial.printf("Temperature: %.2f C | Humidity: %.1f %% | Alarm: %s\n",
    temperatureC, humidityPct, alarmState ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  ds18b20.begin();
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());

  sampleSensors();
  server.on("/api/reading", HTTP_GET, handleReading);
  server.on("/api/reading", HTTP_OPTIONS, []() {
    addCors();
    server.send(204);
  });
  server.begin();
  Serial.println("MediSafe API ready.");
}

void loop() {
  server.handleClient();
  if (millis() - lastSample >= 5000) {
    lastSample = millis();
    sampleSensors();
  }
}
