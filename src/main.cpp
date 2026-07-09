#include <Arduino.h>

const uint8_t dIn = 8;
const uint8_t aIn = 0;
const uint8_t motorPin = 13;
const uint8_t ledPin = 10;
uint16_t switchPoint;
uint16_t airValue;

bool read(uint8_t airValue, uint16_t switchPoint)
{
  uint16_t value = analogRead(aIn);
  bool state = digitalRead(dIn);
  if (!state)
  {
    return false;
  }
  if (value > airValue)
  {
    return false;
  }
  if (value < switchPoint)
  {
    return false;
  }
  return true;
}

void switchMotor(uint8_t motorPin)
{
  if (read(airValue, switchPoint))
  {
    digitalWrite(motorPin, 1);
  }
}

void calibrate(uint16_t *airValue, uint8_t ledPin)
{
  Serial.println("calibrating, keep in air");
  digitalWrite(ledPin, 1);
  uint16_t cumulativeValue = 0;
  for (int i = 0; i < 10; i++)
  {
    cumulativeValue += analogRead(aIn);
  }
  *airValue = (cumulativeValue / 10);
  digitalWrite(ledPin, 0);
  delay(1000);
  Serial.println("calibration complete.");
}

void initHardware(uint8_t motorPin, uint8_t aIn, uint8_t dIn, uint8_t ledPin)
{

  pinMode(motorPin, OUTPUT);
  pinMode(aIn, INPUT);
  pinMode(dIn, INPUT);
  pinMode(ledPin, OUTPUT);
}

void setup()
{
  Serial.begin(9600);
  initHardware(motorPin, aIn, dIn, ledPin);
  calibrate(&airValue, ledPin);
}

void loop()
{
  switchMotor(motorPin);
}