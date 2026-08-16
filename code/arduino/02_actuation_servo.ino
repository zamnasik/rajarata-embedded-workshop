/*
  02_actuation_servo.ino
  IEEE RAS Rajarata — Embedded Systems Workshop, Stage 03

  Builds on 01_sensing_ultrasonic.ino: when the water level rises
  above a threshold (distance drops below it), the servo moves to
  simulate closing a valve / raising an alarm flag.

  Wiring (in addition to the HC-SR04 wiring from stage 1):
    Arduino 5V  -> Servo V+ (red)
    Arduino GND -> Servo GND (brown/black)
    Arduino D6  -> Servo signal (orange/yellow)
*/

#include <Servo.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;

const float ALERT_DISTANCE_CM = 8.0; // tune this to your container

Servo alertServo;
bool alertActive = false;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  alertServo.attach(SERVO_PIN);
  alertServo.write(0); // resting position
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  return (duration * 0.0343) / 2.0;
}

void loop() {
  float distanceCm = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.print(" cm  |  Alert: ");

  // This is the "if / else" from the coding basics stage, doing real work.
  if (distanceCm < ALERT_DISTANCE_CM) {
    alertServo.write(90);   // move to alert position
    alertActive = true;
    Serial.println("ON");
  } else {
    alertServo.write(0);    // return to resting position
    alertActive = false;
    Serial.println("off");
  }

  delay(200);
}
