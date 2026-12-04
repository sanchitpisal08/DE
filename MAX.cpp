
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Define hardware type
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

// Number of LED matrix modules
#define MAX_DEVICES 4

// Chip Select pin
#define CS_PIN 10

// Initialize the display
MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup()
{
    // Initialize display
    myDisplay.begin();

    // Set brightness (0 to 15)
    myDisplay.setIntensity(5);

    // Clear display
    myDisplay.displayClear();

    // Display scrolling text
    myDisplay.displayText(
        "Hello World",
        PA_CENTER,
        75,
        0,
        PA_SCROLL_RIGHT,
        PA_SCROLL_RIGHT
    );
}

void loop()
{
    // Animate the display
    if (myDisplay.displayAnimate())
    {
        // Repeat animation continuously
        myDisplay.displayReset();
    }
}
