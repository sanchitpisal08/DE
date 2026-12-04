
#include "DHT.h"

// Define the digital pin connected to the DHT sensor
#define DHTPIN 2

// Define the type of DHT sensor
#define DHTTYPE DHT11

// Initialize the DHT sensor
DHT dht(DHTPIN, DHTTYPE);

void setup()
{
    // Start Serial Monitor
    Serial.begin(9600);
    Serial.println("DHT11 Sensor Test");

    // Start the DHT sensor
    dht.begin();
}

void loop()
{
    // Wait 2 seconds between readings
    delay(2000);

    // Read humidity
    float humidity = dht.readHumidity();

    // Read temperature in Celsius
    float tempC = dht.readTemperature();

    // Read temperature in Fahrenheit
    float tempF = dht.readTemperature(true);

    // Check for reading errors
    if (isnan(humidity) || isnan(tempC) || isnan(tempF))
    {
        Serial.println("Failed to read from DHT sensor!");
        return;
    }

    // Print humidity
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print("% | ");

    // Print temperature
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.print(" °C (");
    Serial.print(tempF);
    Serial.println(" °F)");
}
