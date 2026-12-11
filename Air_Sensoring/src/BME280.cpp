#include "BME280.h"

// --- Storage Variables ---
volatile ThermoProperties st_ThermoPop = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

static Adafruit_BME280 BME;

void BME_Initialize(void)
{
    Wire.begin(I2C_SDA, I2C_SCL);

    if (!BME.begin(BME280_Adress))
    {
        Serial.println("Error: Sensor BME280 not found !");
        while (true)
        {
            // Blocks the program
        }
        
    }
    
    // Configuration
    BME.setSampling(Adafruit_BME280::MODE_NORMAL,
                            Adafruit_BME280::SAMPLING_X2, // Temperature
                            Adafruit_BME280::SAMPLING_X16, // Pressure
                            Adafruit_BME280::SAMPLING_X1, // Relative Humidity
                            Adafruit_BME280::FILTER_X16); // IIR Filter
                            
    Serial.println("Sensor BME280 OK !");
}

//  * ============================================================================
//  * BME280 HARDWARE CONFIGURATION GUIDE (setSampling Parameters)
//  * ============================================================================
//  * 
//  * 1. OPERATION MODES (sensor_mode):
//  *    - MODE_SLEEP:  Lowest power; suspends all measurements.
//  *    - MODE_FORCED: Single measurement on demand, then returns to sleep.
//  *    - MODE_NORMAL: Continuous automatic cycle (Ideal for FreeRTOS tasks).
//  * 
//  * 2. OVERSAMPLING (sensor_sampling for Temp, Press, and Hum):
//  *    - Sets the number of ADC samples averaged by hardware before data output.
//  *    - Higher values reduce electronic noise and increase resolution up to 20-bit.
//  *    - Options: SAMPLING_NONE, SAMPLING_X1, SAMPLING_X2, SAMPLING_X4, SAMPLING_X8, SAMPLING_X16
//  * 
//  * 3. INTERNAL DIGITAL IIR FILTER (sensor_filter):
//  *    - Suppresses sudden ambient fluctuations (e.g., wind gusts, slamming doors).
//  *    - Smooths out thermodynamic data but increases response latency.
//  *    - Options: FILTER_OFF, FILTER_X2, FILTER_X4, FILTER_X8, FILTER_X16
//  * 
//  * From the Bosch Datasheet:
//  *    - Weather Monitoring:   MODE_FORCED, T_X1, P_X1, H_X1, FILTER_OFF
//  *    - Indoor Navigation:   MODE_NORMAL, T_X2, P_X16, H_X1, FILTER_X16 (Best for stability)
    

void BME_Refresh(void)
{
    st_ThermoPop.f32_Temperature = BME.readTemperature();
    st_ThermoPop.f32_Pressure = BME.readPressure() / 1000.0F; // Converts Pa --> kPa
    st_ThermoPop.f32_RelativeHumidity = BME.readHumidity();
}
