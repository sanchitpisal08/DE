
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Reset pin
#define OLED_RESET -1

// I2C address
#define SCREEN_ADDRESS 0x3C

// Create OLED display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup()
{
    Serial.begin(9600);

    // Initialize OLED display
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
    {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    }

    // Clear display
    display.clearDisplay();

    // Set text size
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    // Set text position
    display.setCursor(0, 24);

    // Display message
    display.println(F("Hello World"));

    // Update OLED screen
    display.display();
}

void loop()
{
    // Nothing needed for static message
}
