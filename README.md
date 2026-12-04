# ESP32 Weather Station

Built by Ujjwal Thakur and Animay Roy. The station displays BMP280 temperature and pressure and DHT22 relative humidity every five seconds.

![Working breadboard weather station](docs/station.webp)

## Run the project

1. Open `WeatherStation/WeatherStation.ino` in Arduino IDE and select ESP32 Dev Module.
2. Install Adafruit BMP280 Library, Adafruit GFX Library, Adafruit SSD1306 and DHT sensor library by Adafruit, including their dependencies.
3. Connect the BMP280 (0x76) and OLED (0x3C) to SDA GPIO33 and SCL GPIO32 ;Connect DHT22 DATA to GPIO13; The modules share 3.3 V and ground.
4. Connect the RGB channels to GPIO25 (red), GPIO26 (green) and GPIO27 (blue), each through a 220-ohm resistor. Connect the common cathode to ground.
5. Upload and open Serial Monitor at 115200 baud.

[Project report and complete wiring table](docs/ESP32_Weather_Station_Report.pdf)
