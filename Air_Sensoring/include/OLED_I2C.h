#ifndef OLED_I2C_H
#define OLED_I2C_H


// --- HARDWARE CONFIGURATIONS ---
#define SCREEN_WIDTH 128   // Screen width in pixels
#define SCREEN_HEIGHT 64   // Screen height in pixels
#define OLED_RESET    -1   // Reset pin (shares the ESP32's reset line)


// Declares the functions for the compiler
void OledInitialize();
void OledLine1(const char txt[]);
void OledLine2(const char txt[]);
void OledLine3(const char txt[]);
void OledUpdate();
void OledUpdate_Static(uint8_t txtSizeLine1, uint8_t txtSizeLine2, int8_t txtSizeLine3);
void oledclear();

#endif // OLED_I2C_H
