/*
  01_sensing_ultrasonic.ino
  IEEE RAS Rajarata — Embedded Systems Workshop, Stage 03

  Reads distance from an HC-SR04 ultrasonic sensor and prints it
  to the Serial Monitor. This is the "water level" reading we'll
  build on for the rest of the workshop.

  Wiring:
    Arduino 5V  -> HC-SR04 VCC
    Arduino GND -> HC-SR04 GND
    Arduino D9  -> HC-SR04 TRIG
    Arduino D10 -> HC-SR04 ECHO
*/

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // 1. Send a short 10-microsecond pulse out on TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 2. Measure how long ECHO stays HIGH (the round-trip time, in microseconds)
  long duration = pulseIn(ECHO_PIN, HIGH);

  // 3. Convert time to distance.
  //    Speed of sound ~0.0343 cm/us. Divide by 2 for the round trip.
  float distanceCm = (duration * 0.0343) / 2.0;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  delay(200); // ~5 readings per second
}
