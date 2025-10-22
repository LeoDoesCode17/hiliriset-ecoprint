#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;  // create servo object

const int SERVO_PIN = 13; // servo signal pin

void setup() {
  Serial.begin(115200);
  myServo.attach(SERVO_PIN); // attach servo to pin 13
  Serial.println("Servo test started");
}

void loop() {
  // Sweep from 0° to 180°
  for (int angle = 0; angle <= 180; angle += 5) {
    myServo.write(angle);
    Serial.print("Angle: ");
    Serial.println(angle);
    delay(20); // small delay for smooth motion
  }

  delay(500); // wait a bit

  // Sweep back from 180° to 0°
  for (int angle = 180; angle >= 0; angle -= 5) {
    myServo.write(angle);
    Serial.print("Angle: ");
    Serial.println(angle);
    delay(20);
  }

  delay(500);
}
