#ifndef THERMO_AIR_H
#define THERMO_AIR_H

#include <Arduino.h>
#include <cmath>
#include <stdint.h>
#include "global_vars.h"

void ThermoCalc(float T_celsius, float P_kpascal, float phi_percent);

#endif