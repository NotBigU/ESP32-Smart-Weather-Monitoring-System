#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <math.h>

constexpr uint8_t SENSOR = 0x76;
constexpr uint8_t SCREEN = 0x3C;

constexpr int RED = 25;
constexpr int GREEN = 26;
constexpr int BLUE = 27;

constexpr uint8_t DHTPIN = 13;
#define DHTTYPE DHT22

Adafruit_BMP280 bmp(&Wire);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);

bool screenReady = false;
bool sensorReady = false;

void rgb(bool r, bool g, bool b) {
  digitalWrite(RED, r);
  digitalWrite(GREEN, g);
  digitalWrite(BLUE, b);
}

bool responds(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void drawHeader() {
  oled.clearDisplay();
  oled.fillRect(0, 0, 128, 12, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  oled.setTextSize(1);
  oled.setCursor(3, 2);
  oled.print("WEATHER STATION");
  oled.setTextColor(SSD1306_WHITE);
}

void showReading(float temperature, float humidity, float pressure) {
  if (!screenReady) return;
  drawHeader();

  // Temperature from the BMP280
  oled.setTextSize(1);
  oled.setCursor(3, 15);
  oled.print("TEMP");
  oled.setTextSize(2);
  oled.setCursor(38, 14);
  oled.print(temperature, 1);

  int tempEndX = oled.getCursorX() + 2;
  oled.drawCircle(tempEndX + 2, 16, 2, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(tempEndX + 7, 15);
  oled.print("C");

  // Relative humidity from the DHT22
  oled.setCursor(3, 34);
  oled.print("HUMIDITY");
  oled.setTextSize(2);
  oled.setCursor(54, 32);
  if (isfinite(humidity)) {
    oled.print(humidity, 1);
  } else {
    oled.print("--.-");
  }
  oled.setTextSize(1);
  oled.print("%");

  // Pressure from the BMP280
  oled.drawFastHLine(0, 51, 128, SSD1306_WHITE);
  oled.setCursor(3, 55);
  oled.print("PRESSURE");
  oled.setCursor(61, 55);
  oled.print(pressure, 1);
  oled.print(" hPa");

  oled.display();
}

void sensorError(const char* msg) {
  sensorReady = false;
  Serial.printf("%s. Retrying in 3 seconds.\n", msg);

  if (screenReady) {
    drawHeader();
    oled.setCursor(3, 24);
    oled.print(msg);
    oled.setCursor(3, 40);
    oled.print("Retrying in 3 sec");
    oled.display();
  }

  for (int i = 0; i < 6; i++) {
    rgb(true, false, false);
    delay(250);
    rgb(false, false, false);
    delay(250);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  rgb(false, false, false);

  Wire.begin(33, 32, 100000);  // SDA = G33, SCL = G32
  dht.begin();                 // DHT22 DATA = G13

  screenReady = responds(SCREEN) &&
                oled.begin(SSD1306_SWITCHCAPVCC, SCREEN, false, false);

  if (screenReady) {
    oled.setTextWrap(false);
  } else {
    Serial.println("OLED unavailable. Readings will appear here.");
  }

  delay(2000);  // Let the DHT22 settle before its first reading.
}

void loop() {
  if (!sensorReady) {
    sensorReady = bmp.begin(SENSOR, 0x58);
  }
  if (!sensorReady) {
    sensorError("Check BMP280 wiring");
    return;
  }

  uint32_t started = millis();

  // Three blue flashes before reading the sensors.
  for (int i = 0; i < 3; i++) {
    rgb(false, false, true);
    delay(60);
    rgb(false, false, false);
    delay(60);
  }

  if (!responds(SENSOR)) {
    sensorError("Check BMP280 wiring");
    return;
  }

  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0f;  // Pa to hPa
  float humidity = dht.readHumidity();

  if (!isfinite(temperature) || !isfinite(pressure) || pressure <= 0) {
    sensorError("BMP280 read failed");
    return;
  }

  if (!isfinite(humidity)) {
    Serial.println("DHT22 humidity read failed. Check DATA on G13.");
  }

  Serial.printf("%.1f C | %.1f%% RH | %.1f hPa\n",
                temperature, humidity, pressure);
  showReading(temperature, humidity, pressure);

  rgb(false, true, false);  // Green after updating the display
  delay(1000);
  rgb(false, true, true);   // Cyan while waiting

  uint32_t elapsed = millis() - started;
  if (elapsed < 5000) {
    delay(5000 - elapsed);
  }
}
