/*
 * Arduino fingerprint door lock
 * Opens a servo latch for enrolled fingers. Send "e" in the Serial Monitor to
 * enrol a finger, or "x" to erase all of them.
 */
#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <Servo.h>

const byte SENSOR_RX = 2, SENSOR_TX = 3;  // Arduino pins: sensor TX goes to 2, sensor RX to 3
const byte SERVO_PIN = 9, GREEN_LED = 6, RED_LED = 7;
const int LOCKED_ANGLE = 0, UNLOCKED_ANGLE = 90;

const unsigned long UNLOCK_MS = 3000;
const byte MAX_WRONG = 5;                  // wrong fingers in a row before a pause
const unsigned long LOCKOUT_MS = 30000;
const int MIN_CONFIDENCE = 60;             // raise this if a wrong finger is ever accepted

SoftwareSerial sensorSerial(SENSOR_RX, SENSOR_TX);
Adafruit_Fingerprint finger(&sensorSerial);
Servo latch;
byte wrongInARow = 0;

void waitForRelease() {
  while (finger.getImage() != FINGERPRINT_NOFINGER) delay(50);
}

bool waitForImage(byte slot) {
  const unsigned long start = millis();
  while (millis() - start < 10000) {
    if (finger.getImage() == FINGERPRINT_OK) return finger.image2Tz(slot) == FINGERPRINT_OK;
    delay(50);
  }
  return false;
}

void enrol() {
  finger.getTemplateCount();
  const int id = finger.templateCount + 1;
  if (id > finger.capacity) {
    Serial.println(F("The sensor is full."));
    return;
  }
  Serial.println(F("Place the finger."));
  if (!waitForImage(1)) {
    Serial.println(F("No clear print. Try again."));
    return;
  }
  Serial.println(F("Lift it."));
  waitForRelease();
  Serial.println(F("Place the same finger again."));
  const bool saved = waitForImage(2) && finger.createModel() == FINGERPRINT_OK && finger.storeModel(id) == FINGERPRINT_OK;
  if (saved) {
    Serial.print(F("Saved as number "));
    Serial.println(id);
  } else {
    Serial.println(F("The two prints did not match. Nothing was saved."));
  }
  waitForRelease();
}

void openDoor() {
  wrongInARow = 0;
  digitalWrite(GREEN_LED, HIGH);
  latch.write(UNLOCKED_ANGLE);
  delay(UNLOCK_MS);
  latch.write(LOCKED_ANGLE);
  digitalWrite(GREEN_LED, LOW);
}

void refuse() {
  Serial.println(F("Refused."));
  digitalWrite(RED_LED, HIGH);
  if (++wrongInARow >= MAX_WRONG) {
    Serial.println(F("Too many wrong fingers. Pausing for 30 seconds."));
    delay(LOCKOUT_MS);
    wrongInARow = 0;
  } else {
    delay(1000);
  }
  digitalWrite(RED_LED, LOW);
}

void checkFinger() {
  if (finger.getImage() != FINGERPRINT_OK) return;
  if (finger.image2Tz() != FINGERPRINT_OK) return;  // smudged print: ask again, do not count it
  const byte result = finger.fingerFastSearch();
  if (result == FINGERPRINT_OK && finger.confidence >= MIN_CONFIDENCE) {
    Serial.print(F("Opened for finger "));
    Serial.println(finger.fingerID);
    openDoor();
  } else if (result == FINGERPRINT_OK || result == FINGERPRINT_NOTFOUND) {
    refuse();
  } else {
    Serial.println(F("Sensor error. Check the wiring."));  // a cable fault is not a wrong finger
  }
  waitForRelease();
}

void setup() {
  Serial.begin(9600);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  latch.write(LOCKED_ANGLE);  // set before attaching so the latch does not twitch open
  latch.attach(SERVO_PIN);

  finger.begin(57600);
  while (!finger.verifyPassword()) {
    Serial.println(F("Fingerprint sensor not found. Retrying."));
    digitalWrite(RED_LED, HIGH);
    delay(1000);
  }
  digitalWrite(RED_LED, LOW);
  finger.getParameters();
  finger.getTemplateCount();
  Serial.print(F("Fingers enrolled: "));
  Serial.print(finger.templateCount);
  Serial.println(F(". Send e to add one, x to erase all."));
}

void loop() {
  const char command = Serial.read();
  if (command == 'e') enrol();
  if (command == 'x') Serial.println(finger.emptyDatabase() == FINGERPRINT_OK ? F("All fingers erased.") : F("Could not erase."));
  checkFinger();
  delay(50);
}
