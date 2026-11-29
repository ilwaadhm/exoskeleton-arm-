/*
 * Elbow Exoskeleton - Arduino Nano
 * ---------------------------------
 * A potentiometer (stand-in for muscle input) controls a 20 kg-cm servo
 * that pulls a cable to help bend the elbow. An I2C LCD shows status.
 *
 * Board:  Arduino Nano (GIAOBOT Dreamer Nano V4.1 clone, needs the CH340 driver)
 * Libs:   Servo (built in), Wire (built in), LiquidCrystal_I2C
 *
 * Wiring (see docs/wiring.md):
 *   Potentiometer wiper -> A7
 *   Servo signal        -> D4
 *   Switch              -> D2 and GND (uses the internal pull-up)
 *   LCD SDA / SCL       -> A4 / A5 (hardware I2C, so there's no pin setting in code)
 */

#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

Servo myServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);   // try 0x3F if the screen stays blank

// Pin setup
const int potPin    = A7;   // Potentiometer wiper
const int servoPin  = 4;    // Servo signal
const int switchPin = 2;    // One side to D2, other side to GND

// Potentiometer range: tune these from the Serial Monitor (9600 baud)
const int potMin = 175;
const int potMax = 600;

// LCD refresh timer (calling lcd.clear() every loop makes it flicker)
unsigned long lastLCDUpdate = 0;
const unsigned long lcdInterval = 200;  // ms

void setup() {
  Serial.begin(9600);

  pinMode(switchPin, INPUT_PULLUP);   // switch pulls the pin to GND when ON

  myServo.attach(servoPin);
  myServo.write(90);                  // neutral position

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Exo Ready");
  lcd.setCursor(0, 1);
  lcd.print("Flip switch ON");

  delay(2000);
}

void loop() {
  // LOW = switch ON (pin connected to GND)
  bool switchOn = (digitalRead(switchPin) == LOW);

  if (!switchOn) {
    // Switch OFF: hold the servo at neutral and show idle status
    myServo.write(90);

    if (millis() - lastLCDUpdate > lcdInterval) {
      lastLCDUpdate = millis();
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("  SWITCH OFF  ");
      lcd.setCursor(0, 1);
      lcd.print("  System idle ");
    }
    return;
  }

  // Switch ON: read the pot and drive the servo
  int rawPot      = analogRead(potPin);
  int constrained = constrain(rawPot, potMin, potMax);
  int servoAngle  = map(constrained, potMin, potMax, 0, 180);

  myServo.write(servoAngle);

  // Debug output, used to calibrate potMin / potMax
  Serial.print("Raw: ");      Serial.print(rawPot);
  Serial.print(" | Servo: "); Serial.println(servoAngle);

  if (millis() - lastLCDUpdate > lcdInterval) {
    lastLCDUpdate = millis();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Pot: ");
    lcd.print(rawPot);
    lcd.setCursor(0, 1);
    lcd.print("Servo: ");
    lcd.print(servoAngle);
    lcd.print((char)223);   // degree symbol
  }
}
