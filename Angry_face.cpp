#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define BUTTON_PIN 4

#define PIR_PIN 27




unsigned long previousBlinkTime = 0;
const unsigned long blinkInterval = 3000; // Blink every 3000 milliseconds

bool isBlinking = false;
unsigned long blinkStartTime = 0;

const unsigned long blinkDuration = 180;

unsigned long buttonPressTime = 0;
unsigned long expressionStartTime = 0;

const unsigned long longPressDuration = 800; // Duration to show the expression (in milliseconds)
const unsigned long expressionDuration = 5000; // Duration to show the expression (in milliseconds)

bool buttonWasPressed = false;
bool expressionActive = false;

  enum Mood {
    NEUTRAL,
    HAPPY,
    SLEEPY,
    SURPRISED,
    ANGRY
  };

  Mood currentMood = NEUTRAL;

  unsigned long lastActivityTime = 0;
  const unsigned long inactivityTimeout = 120000;


Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);






// Angry face
void drawAngry() {
  display.clearDisplay();

  // Left eye
  display.fillCircle(37, 30, 15, SSD1306_WHITE);
  display.fillCircle(30, 30, 3, SSD1306_BLACK);

  // Right eye
  display.fillCircle(91, 30, 15, SSD1306_WHITE);
  display.fillCircle(84, 29, 3, SSD1306_BLACK);

  // Left angry eyebrow
  display.fillCircle(32, 12, 3, SSD1306_WHITE);
  display.fillCircle(36, 14, 2, SSD1306_WHITE);
  display.fillCircle(40, 17, 2, SSD1306_WHITE);
  display.fillCircle(44, 18, 2, SSD1306_WHITE);
  display.fillCircle(48, 19, 2, SSD1306_WHITE);
  display.fillCircle(52, 20, 2, SSD1306_WHITE);
  display.fillCircle(54, 21, 2, SSD1306_WHITE);

  // Black curve separating eyebrow and eye - left side
  display.drawLine(31, 16, 34, 18, SSD1306_BLACK);
  display.drawLine(35, 18, 41, 21, SSD1306_BLACK);
  display.drawLine(41, 21, 46, 22, SSD1306_BLACK);
  display.drawLine(46, 22, 51, 23, SSD1306_BLACK);
  display.drawLine(51, 23, 54, 23, SSD1306_BLACK);

  // Right angry eyebrow
  display.fillCircle(96, 12, 3, SSD1306_WHITE);
  display.fillCircle(92, 14, 2, SSD1306_WHITE);
  display.fillCircle(88, 17, 2, SSD1306_WHITE);
  display.fillCircle(84, 18, 2, SSD1306_WHITE);
  display.fillCircle(80, 19, 2, SSD1306_WHITE);
  display.fillCircle(76, 20, 2, SSD1306_WHITE);
  display.fillCircle(74, 21, 2, SSD1306_WHITE);

  // Black curve separating eyebrow and eye - right side
  display.drawLine(97, 16, 94, 18, SSD1306_BLACK);
  display.drawLine(93, 18, 87, 21, SSD1306_BLACK);
  display.drawLine(87, 21, 82, 22, SSD1306_BLACK);
  display.drawLine(82, 22, 77, 23, SSD1306_BLACK);
  display.drawLine(77, 23, 74, 23, SSD1306_BLACK);

  
  // Angry mouth - rounded rectangular left end
  display.fillRoundRect(45, 49, 11, 7, 2, SSD1306_WHITE);
  display.fillCircle(52, 53, 2, SSD1306_WHITE);
  display.fillCircle(55, 52, 2, SSD1306_WHITE);
  display.fillCircle(58, 52, 2, SSD1306_WHITE);
  display.fillCircle(61, 54, 2, SSD1306_WHITE);
  display.fillCircle(64, 53, 2, SSD1306_WHITE);
  display.fillCircle(67, 54, 2, SSD1306_WHITE);
  display.fillCircle(70, 55, 2, SSD1306_WHITE);
  display.fillCircle(73, 54, 2, SSD1306_WHITE);
  display.fillCircle(76, 53, 2, SSD1306_WHITE);

 // Right fork - thicker and slightly lower
  display.drawLine(76, 52, 80, 47, SSD1306_WHITE);
  display.drawLine(77, 52, 81, 47, SSD1306_WHITE);
  display.drawLine(78, 52, 82, 47, SSD1306_WHITE);

  display.drawLine(76, 52, 80, 58, SSD1306_WHITE);
  display.drawLine(77, 52, 81, 58, SSD1306_WHITE);
  display.drawLine(78, 52, 82, 58, SSD1306_WHITE);

  display.display();
}






void setup() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);

  lastActivityTime = millis();

}





void loop() {
  drawAngry();
} 
