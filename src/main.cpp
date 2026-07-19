#include "sensor.cpp"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
sensor s1(A0, A1);
sensor s2(A2, A3);
const uint8_t motor1 = 8;
const uint8_t motor2 = 9;

void initLCD()
{

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Pot 1: ");
  lcd.setCursor(0, 1);
  lcd.print("Pot 2: ");
}

void display(sensor &s, uint16_t moisture, uint8_t potNo)
{
  moisture = constrain(moisture, 0, s.airValue);
  uint8_t index = map(moisture, 0, s.airValue, 100, 0);
  lcd.setCursor(8, potNo - 1);
  lcd.print("    ");
  lcd.setCursor(8, potNo - 1);

  if (index < 10)
    lcd.print(' ');
  if (index < 100)
    lcd.print(' ');

  lcd.print(index);
  lcd.print('%');
  lcd.print(index);
  lcd.print("%");
}

void switchMotor(sensor &s, uint8_t motorPin)
{
  digitalWrite(motorPin, s.soil_isDry());
}

void setup()
{
  pinMode(motor1, OUTPUT);
  pinMode(motor2, OUTPUT);
  initLCD();
  s1.calibrate();
  s2.calibrate();
  s1.setSwitchPoint();
  s2.setSwitchPoint();
}

void loop()
{
  switchMotor(s1, motor1);
  switchMotor(s2, motor2);
  static unsigned long last;

  if (millis() - last > 200)
  {
    last = millis();

    display(s1, s1.read(), 1);
    display(s2, s2.read(), 2);
  }
}