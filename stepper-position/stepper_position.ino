/*
 * PID Stepper Position Control
 * ============================
 * A stepper motor tracks a target set by a potentiometer, using a hand-written
 * PID controller whose output commands the target step position (via
 * AccelStepper). Demonstrates the PID math explicitly instead of hiding it in
 * a library.
 *
 * Dependency: "AccelStepper" by Mike McCauley (Arduino Library Manager).
 * Hardware: Arduino Uno, ULN2003 + 28BYJ-48 (or any 4-wire driver), a 10k pot.
 *
 * Note: the original sketch powered the pot from spare analog pins for
 * breadboard convenience. That is kept as an option below but, for a clean
 * build, wire the pot to the real 5V and GND rails instead.
 *
 * Author : Ahmed Darwish  <eahmeddarwish@gmail.com>
 * License: MIT
 */

#include <AccelStepper.h>

// ---- Driver pins (ULN2003 IN1..IN4) -------------------------------------- //
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

// ---- Potentiometer ------------------------------------------------------- //
#define POT_PIN A1
// Optional breadboard power (prefer the real 5V/GND rails in a clean build):
#define POT_VCC A2
#define POT_GND A0

// ---- Control ------------------------------------------------------------- //
#define TARGET_POSITION 512           // desired pot reading (0..1023)
const double KP = 0.5, KI = 0.2, KD = 0.1;

AccelStepper stepper(AccelStepper::FULL4WIRE, IN1, IN3, IN2, IN4);
double lastError = 0, integral = 0;

void setup() {
  pinMode(POT_VCC, OUTPUT); digitalWrite(POT_VCC, HIGH);
  pinMode(POT_GND, OUTPUT); digitalWrite(POT_GND, LOW);
  pinMode(POT_PIN, INPUT);

  stepper.setMaxSpeed(2000);
  stepper.setAcceleration(1000);
}

void loop() {
  double error = TARGET_POSITION - analogRead(POT_PIN);

  integral += KI * error;
  double derivative = KD * (error - lastError);
  double output = (KP * error) + integral + derivative;
  lastError = error;

  stepper.moveTo((long)output);       // PID output commands the step target
  stepper.run();
}
