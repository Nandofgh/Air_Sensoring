#ifndef BME280_H
#define BME280_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include "global_vars.h"
#include "pinout.h"

#define BME280_Adress 0x76

void BME_Initialize(void);
void BME_Refresh(void);

#endif