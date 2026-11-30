#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define BUTTON_PIN 4

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

//Sleepy face
void drawSleepy() {
  display.clearDisplay();

  // Left sleepy eye
  display.fillRoundRect(15, 27, 43, 12, 6, SSD1306_WHITE);
  display.fillRoundRect(15, 27, 43, 5, 3, SSD1306_BLACK);

  // Right sleepy eye
  display.fillRoundRect(70, 27, 43, 12, 6, SSD1306_WHITE);
  display.fillRoundRect(70, 27, 43, 5, 3, SSD1306_BLACK);

  // Small relaxed mouth
  display.fillRoundRect(57, 49, 10, 4, 2, SSD1306_WHITE);

  // Sleepy Zs
  display.setTextColor(SSD1306_WHITE);

  // Small Z
  display.setTextSize(1);
  display.setCursor(72, 49);
  display.print("z");

  // Medium Z
  display.setTextSize(1);
  display.setCursor(95, 54);
  display.print("Z");

  // Large Z
  display.setTextSize(2);
  display.setCursor(116, 34);
  display.print("z"); 


  display.display();
}




void setup() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  drawSleepy();
}
