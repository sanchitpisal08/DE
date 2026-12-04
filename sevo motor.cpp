
#include <Servo.h>

// Create a servo object
Servo myServo;

// Define servo signal pin
const int servoPin = 6;

void setup()
{
    // Attach servo to pin 6
    myServo.attach(servoPin);
}

void loop()
{
    // Move servo to 0 degrees
    myServo.write(0);
    delay(1000);

    // Move servo to 90 degrees
    myServo.write(90);
    delay(1000);

    // Move servo to 180 degrees
    myServo.write(180);
    delay(1000);
}
