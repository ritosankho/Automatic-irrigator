#include <Arduino.h>

const uint8_t dIn = 8;       // Digital data from sensor
const uint8_t aIn = 0;       // analog data from sensor
const uint8_t motorPin = 13; // digital pin to toggle
const uint8_t ledPin = 10;   // Calibration LED
uint16_t switchPoint;        // adc value below which it switches
uint16_t airValue;           // adc value the sensor outputs when in air, calculated by calibrate()

bool read(uint8_t airValue, uint16_t switchPoint) // return s true if moisture ie below a certain level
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

void switchMotor(uint8_t motorPin) // switches the motor based on moisture
{
  if (read(airValue, switchPoint))
  {
    digitalWrite(motorPin, 1);
  }
}

void calibrate(uint16_t *airValue, uint8_t ledPin) // calculated airValue, to be called during setup()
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

void initHardware(uint8_t motorPin, uint8_t aIn, uint8_t dIn, uint8_t ledPin) // sets inputs and outputs
{

  pinMode(motorPin, OUTPUT);
  pinMode(aIn, INPUT);
  pinMode(dIn, INPUT);
  pinMode(ledPin, OUTPUT);
}

void setup()
{
  Serial.begin(9600);                       // starts serial comm
  initHardware(motorPin, aIn, dIn, ledPin); // initialises everything
  calibrate(&airValue, ledPin);             // calculates airValue
}

void loop()
{
  switchMotor(motorPin); // conditionally switches the motor
}