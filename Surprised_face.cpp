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



// Surprised face
void drawSurprised() {
  display.clearDisplay();

  // Left eye - larger
  display.fillCircle(50, 27, 13, SSD1306_WHITE);
  display.fillCircle(53, 30, 2, SSD1306_BLACK);

  // Right eye - smaller
  display.fillCircle(77, 28, 10, SSD1306_WHITE);
  display.fillCircle(75, 30, 2, SSD1306_BLACK);

  // Left eyebrow
  display.fillCircle(37, 9, 1, SSD1306_WHITE);
  display.fillCircle(39, 8, 1, SSD1306_WHITE);
  display.fillCircle(40, 6, 1, SSD1306_WHITE);
  display.fillCircle(43, 4, 2, SSD1306_WHITE);
  display.fillCircle(47, 3, 2, SSD1306_WHITE);
  display.fillCircle(50, 4, 2, SSD1306_WHITE);

  // Right eyebrow 
  display.fillCircle(69, 7, 2, SSD1306_WHITE);
  display.fillCircle(73, 6, 2, SSD1306_WHITE);
  display.fillCircle(77, 7, 2, SSD1306_WHITE);
  display.fillCircle(79, 8, 1, SSD1306_WHITE);
  display.fillCircle(81, 9, 1, SSD1306_WHITE);
 
  // Surprised mouth - rounded dome
  display.fillRoundRect(49, 44, 31, 18, 9, SSD1306_WHITE); 
  
  // Square lower section
  display.fillRect(48, 53, 32, 15, SSD1306_WHITE);

  // Upper teeth - black gaps
  display.fillRect(48, 44, 2, 5, SSD1306_BLACK);
  display.fillRect(55, 44, 2, 5, SSD1306_BLACK);
  display.fillRect(62, 44, 2, 5, SSD1306_BLACK);
  display.fillRect(69, 44, 2, 5, SSD1306_BLACK);
  display.fillRect(76, 44, 2, 5, SSD1306_BLACK);
  
  // Line beneath upper teeth
  display.drawLine(48, 49, 78, 49, SSD1306_BLACK);

  // Tiny tongue detail - bottom right
  display.fillEllipse(70, 60, 10, 6, SSD1306_BLACK);

  display.display();
}






void setup() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);

}





void loop() {
  drawSurprised();
}
