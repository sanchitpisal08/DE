
#include <Servo.h>

// Create servo object
Servo doorServo;

// Pin definitions
const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

// Variables
long duration;
int distanceCm;

void setup()
{
    Serial.begin(9600);

    // Set sensor pins
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    // Attach servo motor
    doorServo.attach(servoPin);

    // Start with door closed
    doorServo.write(0);
}

void loop()
{
    // Trigger the ultrasonic sensor
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    // Measure echo pulse
    duration = pulseIn(echoPin, HIGH);

    // Calculate distance in cm
    distanceCm = duration * 0.0343 / 2;

    // Display distance
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.println(" cm");

    // Check object distance
    if (distanceCm > 0 && distanceCm < 15)
    {
        Serial.println("Opening door...");

        // Open door
        doorServo.write(180);

        delay(3000);

        Serial.println("Closing door...");

        // Close door
        doorServo.write(0);

        delay(1000);
    }

    delay(100);
}
