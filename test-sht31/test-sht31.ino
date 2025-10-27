#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SHT31.h>

/*
Library name: Adafruit SSD1306 Library
Library name: Adafruit GFX Library (automatic installed if install Adafruit SSD1306)
Library name: Adafruit SHT31 Library
*/

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCL 22
#define SDA 21
#define OLED_ADDRESS 0x3C
#define SHT31_ADDRESS 0x45

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_SHT31 sht31 = Adafruit_SHT31();

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA, SCL);  // SDA, SCL untuk ESP32
  setupSHT31();
  setupOLED();
}

void setupOLED() {
  // Inisialisasi OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not found!");
    while (1)
      ;
  } else {
    Serial.println("OLED OK!");
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Ready!");
  display.display();
  delay(2000);
}

void setupSHT31() {
  // Inisialisasi sensor SHT31
  if (!sht31.begin(SHT31_ADDRESS)) {
    Serial.println("SHT31 not found!");
    while (1) delay(1);
  } else {
    Serial.println("SHT31 OK!");
  }
}

float readHumidity() {
  return sht31.readHumidity();
}

float readTemperature() {
  return sht31.readTemperature();
}

void loop() {
  float temp = readTemperature();
  float hum = readHumidity();

  if (!isnan(temp) && !isnan(hum)) {
    Serial.print("Temp *C = ");
    Serial.print(temp);
    Serial.print("\tHum. % = ");
    Serial.println(hum);

    // Tampilkan ke OLED
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("SHT31 Sensor");
    display.print("Temp: ");
    display.print(temp, 1);
    display.println(" C");
    display.print("Hum : ");
    display.print(hum, 1);
    display.println(" %");
    display.display();
  } else {
    Serial.println("Failesensor!");
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Sensor Error!");
    display.display();
  }

  delay(2000);
}