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

const unsigned long doubleTapInterval = 350;

bool waitingForSecondTap = false;
unsigned long firstTapTime = 0;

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







//Base face
void drawRobot(bool blinking) {
  display.clearDisplay();

  if (!blinking) {
    // Left eye
    display.fillRoundRect(15, 12, 43, 36, 7, SSD1306_WHITE);

    // Right eye
    display.fillRoundRect(70, 12, 43, 36, 7, SSD1306_WHITE);

    // Pupils looking towards each other
    display.fillRoundRect(39, 21, 13, 19, 4, SSD1306_BLACK);
    display.fillRoundRect(74, 21, 13, 19, 4, SSD1306_BLACK);

    // Eye highlights
    display.fillCircle(42, 25, 2, SSD1306_WHITE);
    display.fillCircle(77, 25, 2, SSD1306_WHITE);
  } else {
    // Closed eyes
    display.drawLine(19, 30, 54, 30, SSD1306_WHITE);
    display.drawLine(74, 30, 109, 30, SSD1306_WHITE);
  }

  // Little smile
  display.drawLine(57, 54, 61, 57, SSD1306_WHITE);
  display.drawLine(61, 57, 67, 57, SSD1306_WHITE);
  display.drawLine(67, 57, 71, 54, SSD1306_WHITE);

  display.display();
}






//Happy face
void drawThickLine(int x1, int y1, int x2, int y2)
{
  for (int i = -2; i <= 2; i++) {
    display.drawLine(x1, y1 + i, x2, y2 + i, SSD1306_WHITE);
  }
}

void drawHappy() {
  display.clearDisplay();

  // Left happy eye
  drawThickLine(27, 30, 33, 21);
  drawThickLine(33, 21, 41, 18);
  drawThickLine(41, 18, 49, 21);
  drawThickLine(49, 21, 55, 30);

  // Right happy eye
  drawThickLine(73, 30, 79, 21);
  drawThickLine(79, 21, 87, 18);
  drawThickLine(87, 18, 95, 21);
  drawThickLine(95, 21, 101, 30);

  // Left blush or heart
  display.fillCircle(19, 40, 2, SSD1306_WHITE);
  display.fillCircle(24, 42, 2, SSD1306_WHITE);
  display.fillCircle(29, 40, 2, SSD1306_WHITE);
  display.fillCircle(24, 45, 1, SSD1306_WHITE);

  // Right blush or heart
  display.fillCircle(99, 40, 2, SSD1306_WHITE);
  display.fillCircle(104, 42, 2, SSD1306_WHITE);
  display.fillCircle(109, 40, 2, SSD1306_WHITE);
  display.fillCircle(104, 45, 1, SSD1306_WHITE);

  // Happy half-circle mouth
  int centerX = 64;
  int centerY = 44;
  int radius = 15;

  for (int y = 0; y <= radius; y++) {
    int halfWidth = sqrt(radius * radius - y * y);

    display.drawFastHLine(
      centerX - halfWidth,
      centerY + y,
      2 * halfWidth + 1,
      SSD1306_WHITE
    );
  }

  display.display();
}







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


  display.display();
}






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
    bool buttonIsPressed = digitalRead(BUTTON_PIN) == LOW;

  // Detect a new button press
  if (buttonIsPressed && !buttonWasPressed) {
    buttonWasPressed = true;
    lastActivityTime = millis();

    if (waitingForSecondTap &&
        millis() - firstTapTime <= doubleTapInterval) {

      // Second tap detected
      waitingForSecondTap = false;
      expressionActive = true;
      expressionStartTime = millis();
      currentMood = ANGRY;
    }
    else {
      // First tap detected
      waitingForSecondTap = true;
      firstTapTime = millis();
    }
  }

  // Reset button state after release
  if (!buttonIsPressed) {
    buttonWasPressed = false;
  }

  // First tap timed out: trigger HAPPY
  if (waitingForSecondTap &&
      millis() - firstTapTime > doubleTapInterval) {

    waitingForSecondTap = false;
    expressionActive = true;
    expressionStartTime = millis();
    currentMood = HAPPY;
  }

  if (expressionActive &&
    millis() - expressionStartTime < expressionDuration) {

  if (currentMood == HAPPY) {
    drawHappy();
  }
  else if (currentMood == ANGRY) {
    drawAngry();
  }

  return;
}

  expressionActive = false;

  // PIR and inactivity logic
  if (digitalRead(PIR_PIN) == HIGH) {
    lastActivityTime = millis();
    currentMood = SURPRISED;
    drawSurprised();
  }
  else if (millis() - lastActivityTime >= inactivityTimeout) {
    currentMood = SLEEPY;
    drawSleepy();
  } else {
  currentMood = NEUTRAL;

  // Start blinking
  if (!isBlinking &&
      millis() - previousBlinkTime >= blinkInterval) {
    isBlinking = true;
    blinkStartTime = millis();
  }

  // Finish blinking
  if (isBlinking &&
      millis() - blinkStartTime >= blinkDuration) {
    isBlinking = false;
    previousBlinkTime = millis();
  }

  drawRobot(isBlinking);
 }
} 
