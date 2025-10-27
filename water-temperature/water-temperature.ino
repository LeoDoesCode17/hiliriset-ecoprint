// Contoh: PID sederhana untuk DS18B20 + Servo (Arduino/ESP)
#include <OneWire.h> // OneWire Library by Jim Studt / Paul Stoffregen
#include <DallasTemperature.h> // DallasTemperature Library by Miles Burton
#include <Servo.h>

// Pin config
#define ONE_WIRE_BUS 2  // data DS18B20
#define SERVO_PIN 9
#define SOLENOID_PIN 8  // optional fail-safe solenoid (HIGH = gas ON)
#define LED_ERR 13

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
Servo valveServo;

// PID params (mulailah dari nilai kecil dan tuning)
double Kp = 3.0;
double Ki = 0.2;
double Kd = 1.0;

double setpoint = 95.0;  // contoh: jaga 95°C
double dt = 1.0;         // detik (sesuaikan dengan pembacaan DS18B20)
double integral = 0.0;
double lastError = 0.0;
double lastMeasured = 0.0;

// mapping servo
int minAngle = 10;  // penyesuaian mekanis
int maxAngle = 170;

unsigned long lastMillis = 0;

// moving average buffer
const int MA_N = 3;
double maBuf[MA_N];
int maIdx = 0;

void setup() {
  Serial.begin(115200);
  sensors.begin();
  valveServo.attach(SERVO_PIN);
  pinMode(SOLENOID_PIN, OUTPUT);
  pinMode(LED_ERR, OUTPUT);
  digitalWrite(SOLENOID_PIN, LOW);  // start closed (fail-safe)
  for (int i = 0; i < MA_N; i++) maBuf[i] = 0.0;
}

double movingAverage(double newVal) {
  maBuf[maIdx] = newVal;
  maIdx = (maIdx + 1) % MA_N;
  double s = 0;
  for (int i = 0; i < MA_N; i++) s += maBuf[i];
  return s / MA_N;
}

void loop() {
  unsigned long now = millis();
  if (now - lastMillis < (unsigned long)(dt * 1000)) return;
  lastMillis = now;

  // request & read
  sensors.requestTemperatures();
  double temp = sensors.getTempCByIndex(0);
  if (temp == DEVICE_DISCONNECTED_C) {
    Serial.println("Sensor error! shutting off gas.");
    digitalWrite(SOLENOID_PIN, LOW);
    digitalWrite(LED_ERR, HIGH);
    // set servo to closed position
    valveServo.write(minAngle);
    return;
  }
  digitalWrite(LED_ERR, LOW);
  double meas = movingAverage(temp);

  // PID compute
  double error = setpoint - meas;
  integral += error * dt;

  // anti-windup: clamp integral if output saturates (simple approach)
  // compute unclamped output
  double deriv = (error - lastError) / dt;
  double output = Kp * error + Ki * integral + Kd * deriv;

  // map output to 0..100
  double outPct = output;  // treat PID output as percent directly
  if (outPct > 100.0) {
    outPct = 100.0;
    integral -= error * dt;
  }  // anti-windup step
  if (outPct < 0.0) {
    outPct = 0.0;
    integral -= error * dt;
  }

  // deadband: jika dalam ±0.3°C, jangan ubah
  if (fabs(error) < 0.3) {
    // optionally reduce integral accumulation
    // integral = integral; // no change
  }

  // map percent ke servo angle
  int angle = map((int)outPct, 0, 100, minAngle, maxAngle);
  valveServo.write(angle);

  // enable gas if > 0 (and solenoid present)
  if (outPct > 0.5) digitalWrite(SOLENOID_PIN, HIGH);
  else digitalWrite(SOLENOID_PIN, LOW);

  // debug
  Serial.print("T:");
  Serial.print(meas);
  Serial.print(" SP:");
  Serial.print(setpoint);
  Serial.print(" Err:");
  Serial.print(error);
  Serial.print(" Out%:");
  Serial.print(outPct);
  Serial.print(" Angle:");
  Serial.println(angle);

  lastError = error;
}