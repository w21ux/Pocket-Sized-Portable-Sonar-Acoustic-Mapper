
#include <Stepper.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT,
  &Wire, -1
);

// STEPPER
#define STEPS 2048

Stepper motor(STEPS, 8, 10, 9, 11);

// ULTRASONIC
#define TRIG 6
#define ECHO 7

// SOUND SENSOR
#define SOUND_PIN A0

// JOYSTICK
#define JOY_X A1
#define JOY_Y A2
#define JOY_SW 2

// LED
#define LED 3

// SETTINGS
int rangeOptions[] = {60, 120, 200};
int rangeIndex = 0;

int maxRange = 60;

float angle = -60;
int direction = 1;

bool autoMode = true;

int soundThreshold = 650;
int previousSound = 0;

unsigned long lastSoundAlert = 0;
unsigned long lastButtonPress = 0;

bool objectDetected = false;

float distanceCM = 0;

// ------------------------------------------------
// ULTRASONIC DISTANCE
// ------------------------------------------------

float getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
    pulseIn(ECHO, HIGH, 12000);

  if (duration == 0) {
    return maxRange + 1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}

// ------------------------------------------------
// SOUND DETECTION
// ------------------------------------------------

void detectSound() {

  int soundValue = analogRead(SOUND_PIN);

  int spike = abs(soundValue - previousSound);

  if (spike > soundThreshold &&
      millis() - lastSoundAlert > 700) {

    lastSoundAlert = millis();

    digitalWrite(LED, HIGH);
  }

  if (millis() - lastSoundAlert > 250) {
    digitalWrite(LED, LOW);
  }

  previousSound = soundValue;
}

// ------------------------------------------------
// RADAR DISPLAY
// ------------------------------------------------

void drawRadar() {

  display.clearDisplay();

  // Radar center
  int cx = 64;
  int cy = 62;

  int radius = 50;

  // Range rings
  display.drawCircle(cx, cy, 20, SSD1306_WHITE);
  display.drawCircle(cx, cy, 35, SSD1306_WHITE);
  display.drawCircle(cx, cy, 50, SSD1306_WHITE);

  // Baseline
  display.drawLine(5, cy, 123, cy, SSD1306_WHITE);

  // Current angle
  float rad = angle * PI / 180.0;

  int beamX = cx + radius * sin(rad);
  int beamY = cy - radius * cos(rad);

  display.drawLine(cx, cy, beamX, beamY, SSD1306_WHITE);

  // Object plotting
  if (objectDetected) {

    int r = map(
      constrain(distanceCM, 0, maxRange),
      0, maxRange,
      0, radius
    );

    int objX = cx + r * sin(rad);
    int objY = cy - r * cos(rad);

    display.fillCircle(objX, objY, 3, SSD1306_WHITE);
  }

  // Information
  display.setCursor(0, 0);

  display.print(autoMode ? "AUTO" : "MAN");

  display.setCursor(42, 0);
  display.print("R:");
  display.print(maxRange);

  display.setCursor(0, 11);
  display.print("A:");
  display.print((int)angle);

  display.print(" D:");
  if (distanceCM <= maxRange) {
    display.print((int)distanceCM);
    display.print("cm");
  } else {
    display.print("--");
  }

  // Sound alert
  if (millis() - lastSoundAlert < 250) {
    display.setCursor(75, 11);
    display.print("SOUND!");
  }

  display.display();
}

// ------------------------------------------------
// JOYSTICK CONTROL
// ------------------------------------------------

void joystickControl() {

  int x = analogRead(JOY_X);

  if (digitalRead(JOY_SW) == LOW) {

    if (millis() - lastButtonPress > 300) {

      unsigned long pressStart = millis();

      while (digitalRead(JOY_SW) == LOW) {
        delay(10);
      }

      unsigned long duration =
        millis() - pressStart;

      if (duration > 1000) {

        rangeIndex++;
        if (rangeIndex > 2) rangeIndex = 0;

        maxRange = rangeOptions[rangeIndex];

      } else {

        autoMode = !autoMode;
      }

      lastButtonPress = millis();
    }
  }

  if (!autoMode) {

    if (x < 350 && angle > -60) {
      motor.step(-2);
      angle -= 360.0 * 2 / STEPS;
    }

    if (x > 650 && angle < 60) {
      motor.step(2);
      angle += 360.0 * 2 / STEPS;
    }
  }
}

// ------------------------------------------------
// SETUP
// ------------------------------------------------

void setup() {

  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(SOUND_PIN, INPUT);

  pinMode(JOY_SW, INPUT_PULLUP);

  pinMode(LED, OUTPUT);

  motor.setSpeed(10);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {

    Serial.println("OLED NOT FOUND");
    while (1);
  }

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(15, 25);
  display.println("SONAR SYSTEM");

  display.display();

  delay(1500);
}

// ------------------------------------------------
// MAIN LOOP
// ------------------------------------------------

void loop() {

  detectSound();

  joystickControl();

  if (autoMode) {

    // Move motor one step
    motor.step(direction);

    angle += direction * 360.0 / STEPS;

    // Sweep limits
    if (angle >= 60) {
      angle = 60;
      direction = -1;
    }

    if (angle <= -60) {
      angle = -60;
      direction = 1;
    }
  }

  // Measure distance
  distanceCM = getDistance();

  objectDetected =
    distanceCM > 2 && distanceCM <= maxRange;

  // Display radar
  drawRadar();

  delay(20);
}
