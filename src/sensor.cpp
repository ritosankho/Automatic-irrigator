

#include <Arduino.h>
// #include <Servo.h>
// Servo s1;
// Servo s2;
class sensor
{
private:
    uint8_t pin;
    uint8_t potPin;
    uint16_t switchPoint;

public:
    uint16_t airValue;

    sensor(uint8_t attachPin, uint8_t pPin)
    {
        pin = attachPin;
        potPin = pPin;
        pinMode(pin, INPUT);
        pinMode(potPin, INPUT);
    }

    void calibrate()
    {

        Serial.println("calibrating, keep in air");

        uint16_t cumulativeValue = 0;
        for (uint8_t i = 0; i < 10; i++)
        {
            cumulativeValue += analogRead(pin);
        }
        airValue = (cumulativeValue / 10);
        cumulativeValue = 0;

        delay(1000);
        Serial.println("calibration complete.");
    }
    uint16_t read()
    {
        uint16_t totalValue = 0;
        for (uint8_t i = 0; i < 5; i++)
        {
            totalValue += analogRead(pin);
            delay(2);
        }
        return (totalValue / 5);
    }

    bool soil_isDry()
    {
        uint16_t value = read();
        // Serial.println(value);

        if (value + 5 >= airValue)
        {
            return false;
        }
        if (value < switchPoint)
        {
            return false;
        }
        return true;
    }

    bool soil_isWet()
    {

        uint16_t value = read();
        Serial.println(value);

        if (value < switchPoint)
        {
            return true;
        }
        return false;
    }

    void setSwitchPoint()
    {
        uint16_t cumulativeValue = 0;
        for (int i = 0; i < 10; i++)
        {
            cumulativeValue += analogRead(potPin);
            delay(2);
        }
        int avg = (cumulativeValue / 10);

        switchPoint = map(avg, 0, 1023, 300, 630);
        cumulativeValue = 0;
    }
};
