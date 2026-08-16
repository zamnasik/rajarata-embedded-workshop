/*
  03_final_project_esp32.ino
  IEEE RAS Rajarata — Embedded Systems Workshop, Stage 05

  Same sensing + actuation logic as the Arduino stage, ported to
  ESP32, plus a simple CSV line over Serial so the Python dashboard
  (water_level_dashboard.py) can plot it live.

  Wiring:
    ESP32 3V3  -> HC-SR04 VCC   (or 5V if your module needs it)
    ESP32 GND  -> HC-SR04 GND
    ESP32 GPIO4  -> HC-SR04 TRIG
    ESP32 GPIO5  -> HC-SR04 ECHO
    ESP32 GPIO18 -> Servo signal
    ESP32 5V/GND -> Servo power/ground

  Serial output format (one line per reading):
    distance_cm,alert_state
    e.g.  23.4,0
          6.1,1
*/

#include <ESP32Servo.h>

const int TRIG_PIN = 4;
const int ECHO_PIN = 5;
const int SERVO_PIN = 18;

const float ALERT_DISTANCE_CM = 8.0;

Servo alertServo;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  alertServo.attach(SERVO_PIN);
  alertServo.write(0);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return -1; // no echo received
  return (duration * 0.0343) / 2.0;
}

void loop() {
  float distanceCm = readDistanceCm();

  if (distanceCm > 0) {
    int alertState = 0;

    if (distanceCm < ALERT_DISTANCE_CM) {
      alertServo.write(90);
      alertState = 1;
    } else {
      alertServo.write(0);
      alertState = 0;
    }

    // CSV line the Python dashboard reads
    Serial.print(distanceCm);
    Serial.print(",");
    Serial.println(alertState);
  }

  delay(100); // ~10 readings per second
}
