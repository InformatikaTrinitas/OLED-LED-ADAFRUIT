#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Wire.begin(21, 22); // SDA=21, SCL=22

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  displayRobotImut();
  delay(1000);

  displayRobotBlink();
  delay(250);
}

//
// Wajah Robot Imut
//
void displayRobotImut() {
  display.clearDisplay();

  // Kepala
  display.drawRoundRect(10, 5, 108, 54, 10, SSD1306_WHITE);

  // Mata bulat
  display.fillCircle(45, 32, 8, SSD1306_WHITE);
  display.fillCircle(83, 32, 8, SSD1306_WHITE);

  // Mulut senyum (custom arc)
  drawSmile(64, 42, 15);

  // Teks
  display.setCursor(32, 0);
  display.print("ROBOT IMUT");

  display.display();
}

//
// Mata kedip
//
void displayRobotBlink() {
  display.clearDisplay();

  // Kepala
  display.drawRoundRect(10, 5, 108, 54, 10, SSD1306_WHITE);

  // Mata garis (kedip)
  display.drawLine(37, 32, 53, 32, SSD1306_WHITE);
  display.drawLine(75, 32, 91, 32, SSD1306_WHITE);

  // Mulut senyum
  drawSmile(64, 42, 15);

  display.display();
}

//
// Mulut senyum manual (pengganti drawArc)
//
void drawSmile(int cx, int cy, int r) {
  for (int angle = 200; angle <= 340; angle++) {
    float rad = angle * 3.1415926 / 180.0;
    int x = cx + cos(rad) * r;
    int y = cy + sin(rad) * r;
    display.drawPixel(x, y, SSD1306_WHITE);
  }
}
