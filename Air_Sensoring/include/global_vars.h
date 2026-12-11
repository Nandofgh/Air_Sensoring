#ifndef GLOBAL_VARS_H
#define GLOBAL_VARS_H

#include "pinout.h"
// --- UTILIZED PINS ---
#define I2C_SCL PIN_D22
#define I2C_SDA PIN_D21
#define LED_INTERN PIN_D2

// --- GLOBAL VARIABLES  ---
// OLED BUFFERS
typedef struct
{
    char ca_line1[40];
    char ca_line2[18];
    char ca_line3[18];
}OLED_Buffer;

extern OLED_Buffer st_OLED_Buff;


// MEASUREMENT VARIABLES
typedef struct
{
    float f32_Temperature;
    float f32_Pressure;
    float f32_RelativeHumidity;
    float f32_Enthalpy;
    float f32_Density;
    float f32_PWsat;
}ThermoProperties;

extern volatile ThermoProperties st_ThermoPop;

// --- MQTT & Wi-Fi CONFIGURATIONS ---
#define WIFI_SSID       "user"
#define WIFI_PASSWORD   "password"
#define MQTT_BROKER     "IPv4" // Broker's IPv4
#define MQTT_PORT       1883

// Topic for publishing the thermodynamics data
#define MQTT_TOPIC_DATA "esp32/thermo/data"


// --- CONSTANTS ---
#define def_Sensor_Rate 500

#endif