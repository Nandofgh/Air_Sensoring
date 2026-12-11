#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <stdint.h>

#include "OLED_I2C.h"
#include "global_vars.h"



// Variables for the scroll
int16_t i16_x = 0; // Current horizontal position (x) where the text starts
int16_t i16_minX = 0; // Left side limit

// Text buffer
OLED_Buffer st_OLED_Buff;

// Creates the object for the OLED screen using Adafruit library
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ------------------  FUNCTION TO INITIALIZE THE DISPLAY ---------------------
void OledInitialize() 
{
    // Initialize the I2C communication with the device (screen)
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialize the OLED chip (SSD1306) on its standard I2C address 0x3c
    if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) 
    {
        Serial.println(F("Error: couldn't initialize SSD1306 OLED"));
        while (1)
        {
            // Blocks the program
        }
    }

    // Sets the initial position to the right limit of the screen
    // In this case the text appears on screen from right to left
    i16_x = oled.width(); 
}


// ----------------- FUNCTIONS TO COPY A STRING TO EACH OF THE DISPLAY'S LINES -----------------
void OledLine1(const char txt[]) 
{
    // strcpy(st_OLED_Buff.ca_line1, txt);
    snprintf(st_OLED_Buff.ca_line1, sizeof(st_OLED_Buff.ca_line1), "%s", txt);
    // By default, each character is 6 pixels wide. Since the first line has a font size of 2, each character takes 6*2 = 12 pixels
    // Using this metric we can calculate how many pixels the whole text has (first line only)
    // The negative sign means the text is "hidden" from the left side of the screen (x < 0)
    i16_minX = -12 * strlen(st_OLED_Buff.ca_line1); 
}

void OledLine2(const char txt[]) 
{
    // strcpy(st_OLED_Buff.ca_line2, txt);
    snprintf(st_OLED_Buff.ca_line2, sizeof(st_OLED_Buff.ca_line2), "%s", txt);
}

void OledLine3(const char txt[]) 
{
    // strcpy(st_OLED_Buff.ca_line3, txt);
    snprintf(st_OLED_Buff.ca_line3, sizeof(st_OLED_Buff.ca_line3), "%s", txt);
}


// ----------------------- DYNAMIC TEXT UPDATE (Scroll) ------------------------
void OledUpdate() 
{
    // 1. Clear the display buffer (not the struct with the lines 1 to 3)
    oled.clearDisplay();

    // 2. Configurations of how the text is printed
    oled.setTextWrap(false);          // Disables the automatic line break;
    oled.setTextSize(2);              // Sets the font size to 2 (less than this is a waste of the yellow pixels,
                                      // more than this leaks into the blue ones);
    oled.setTextColor(SSD1306_WHITE); // Defines the color of the text (doesn't really matter);
    // Sets the extended character table with special symbols
    oled.cp437(true);  


    // 3. Positions the cursor at the dynamic position (X,Y=0) --> first line with scroll
    oled.setCursor(i16_x, 0); // The cursor is where text will be printed. It begins on the right side
    oled.print(st_OLED_Buff.ca_line1);

    i16_x --; // In the next loop, the text will be printed one pixel to the left
    if (i16_x < i16_minX)
    {
        // Once the text has scrolled completely off the left edge, reset it to the right edge
        i16_x = oled.width();
    }

    
    // 4. Prints the second line statically
    oled.setCursor(0, 20); // Second line: (0,20)
    oled.println(st_OLED_Buff.ca_line2);

    // 5. Prints the third line statically
    oled.setCursor(0, 40); // Third line: (0,40)
    oled.println(st_OLED_Buff.ca_line3);

    // 6. Updates the display
    oled.display();
}


// -------------------------- STATIC TEXT UPDATE -----------------------------
void OledUpdate_Static(uint8_t txtSizeLine1, uint8_t txtSizeLine2, int8_t txtSizeLine3) 
{
    // Setup
    oled.clearDisplay();
    oled.setTextWrap(false);
    oled.setTextColor(SSD1306_WHITE); 
    // oled.cp437(true);
    
    // Line 1
    oled.setTextSize(txtSizeLine1);      
    oled.setCursor(0, 0); 
    oled.println(st_OLED_Buff.ca_line1);

    // Line 2
    oled.setTextSize(txtSizeLine2);      
    oled.setCursor(0, 20);  
    oled.println(st_OLED_Buff.ca_line2);

    // Line 3
    oled.setTextSize(txtSizeLine3);      
    oled.setCursor(0, 40); 
    oled.println(st_OLED_Buff.ca_line3);

    // Update
    oled.display();
}

// ------------------- CLEAR DISPLAY ---------------------
void oledclear()
{
    st_OLED_Buff.ca_line1[0] = '\0';
    st_OLED_Buff.ca_line2[0] = '\0';
    st_OLED_Buff.ca_line3[0] = '\0';
    OledUpdate_Static(1, 1, 1);
}
