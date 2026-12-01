/*
  Smart Automatic Gate - Final Documentation Sketch
  Mech I / Basic E - Fall 2026

  Hardware:
  HC-SR04 TRIG D10, ECHO D11, VCC Arduino 5V, GND Arduino GND
  SG90 signal D9, red external regulated 5V, brown external GND
  Red LED D6 and Green LED D7, each through a 220-ohm resistor
  Arduino GND connected to external supply GND; positive rails separate

  The two angle constants may require adjustment to match the mounting
  direction of the physical barrier. Verify them against the sketch
  currently programmed on the completed project before uploading.

  References/assistance: Arduino Servo library/example; ChatGPT assisted
  with sketch structure, wiring explanations, and debugging discussion.
  Classroom demonstration only, not a safety-rated access-control gate.
*/
#include <Servo.h>

const byte SERVO_PIN = 9;
const byte TRIG_PIN = 10;
const byte ECHO_PIN = 11;
const byte RED_LED_PIN = 6;
const byte GREEN_LED_PIN = 7;

// Adjust these angles if the physical servo is mounted differently.
const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;
const float OPEN_DISTANCE_CM = 15.0;
const float CLEAR_DISTANCE_CM = 20.0;
const unsigned long CLOSE_DELAY_MS = 2000;

Servo gateServo;
bool gateOpen = false;
unsigned long clearSince = 0;

void setGate(bool open) {
  gateServo.write(open ? OPEN_ANGLE : CLOSED_ANGLE);
  digitalWrite(RED_LED_PIN, open ? LOW : HIGH);
  digitalWrite(GREEN_LED_PIN, open ? HIGH : LOW);
  gateOpen = open;
  Serial.println(open ? "Gate opening" : "Gate closing");
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long echoTime = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (echoTime == 0) return -1.0; // invalid echo; do not trigger closing
  return echoTime * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  gateServo.attach(SERVO_PIN);
  setGate(false);
}

void loop() {
  float distance = readDistanceCm();
  if (distance < 0) {
    Serial.println("No echo - waiting for valid reading");
    clearSince = 0;
    delay(100);
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= OPEN_DISTANCE_CM) {
    clearSince = 0;
    if (!gateOpen) setGate(true);
  } else if (gateOpen && distance >= CLEAR_DISTANCE_CM) {
    if (clearSince == 0) clearSince = millis();
    if (millis() - clearSince >= CLOSE_DELAY_MS) {
      setGate(false);
      clearSince = 0;
    }
  } else {
    clearSince = 0;
  }
  delay(100);
}
