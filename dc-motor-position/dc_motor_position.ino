/*
 * PID DC-Motor Position Control (with quadrature encoder)
 * =======================================================
 * A DC motor is driven to a target shaft position set by a potentiometer.
 * A quadrature encoder reports the actual position; a PID loop closes the gap
 * by setting motor direction + PWM. Turn the pot and the shaft follows.
 *
 * Dependency: "PID" by Brett Beauregard (Arduino Library Manager).
 * Hardware: Arduino Uno, DC motor + driver (e.g. L298N), quadrature encoder
 * on interrupt pins D2/D3, a 10k potentiometer on A0.
 *
 * Author : Ahmed Darwish  <eahmeddarwish@gmail.com>
 * License: MIT
 */

#include <PID_v1.h>

// ---- Pins ---------------------------------------------------------------- //
#define MOT_ENABLE 6      // PWM speed
#define MOT_FWD    4      // direction A
#define MOT_REV    7      // direction B
#define ENCODER_A  2      // must be an interrupt pin
#define ENCODER_B  3      // must be an interrupt pin
#define POT_PIN    A0

// ---- Encoder / motion ---------------------------------------------------- //
const int PPR = 1600;                 // encoder pulses per revolution
volatile int  lastEncoded  = 0;
volatile long encoderValue = 0;

// ---- PID ----------------------------------------------------------------- //
double kp = 5.0, ki = 1.0, kd = 0.01; // tune for your motor
double input = 0, output = 0, setpoint = 0;
PID myPID(&input, &output, &setpoint, kp, ki, kd, DIRECT);

void setup() {
  Serial.begin(9600);
  pinMode(MOT_ENABLE, OUTPUT);
  pinMode(MOT_FWD, OUTPUT);
  pinMode(MOT_REV, OUTPUT);
  pinMode(ENCODER_A, INPUT_PULLUP);
  pinMode(ENCODER_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_A), updateEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_B), updateEncoder, CHANGE);

  TCCR1B = (TCCR1B & 0b11111000) | 1;  // 31 kHz PWM to silence motor whine

  myPID.SetMode(AUTOMATIC);
  myPID.SetSampleTime(1);
  myPID.SetOutputLimits(-125, 125);    // max PWM magnitude in either direction
}

void loop() {
  // Map the pot (0..1023) to one full revolution of encoder counts.
  setpoint = map(analogRead(POT_PIN), 0, 1023, 0, PPR);
  input = encoderValue;
  myPID.Compute();
  driveMotor(output);
}

// Drive direction from the sign of the PID output, speed from its magnitude.
void driveMotor(int out) {
  if (out >= 0) { digitalWrite(MOT_REV, LOW);  digitalWrite(MOT_FWD, HIGH); }
  else          { digitalWrite(MOT_FWD, LOW);  digitalWrite(MOT_REV, HIGH); }
  analogWrite(MOT_ENABLE, abs(out));
}

// Full quadrature decode: valid transitions step the count up or down.
void updateEncoder() {
  int MSB = digitalRead(ENCODER_A);
  int LSB = digitalRead(ENCODER_B);
  int encoded = (MSB << 1) | LSB;
  int sum = (lastEncoded << 2) | encoded;
  if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encoderValue++;
  else if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encoderValue--;
  lastEncoded = encoded;
}
