#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define I2C_SDA 4
#define I2C_SCL 5

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;

void setup() {
  Wire.begin(I2C_SDA, I2C_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  aht.begin();
  if (!bmp.begin(0x77)) {
    bmp.begin(0x76);
  }
}

void loop() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);
  
  float pressure_mmhg = bmp.readPressure() * 0.00750062;

  display.clearDisplay();
  
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("METEO STATION");

  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(temp.temperature, 1);
  display.println(" C");

  display.setCursor(0, 34);
  display.print(humidity.relative_humidity, 1);
  display.println(" %");

  display.setTextSize(1);
  display.setCursor(0, 54);
  display.print("Press: ");
  display.print(pressure_mmhg, 1);
  display.println(" mmHg");

  display.display();
  delay(2000);
}
