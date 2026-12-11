#include "main.h"


void Task_Sensor_Drive(void *pvParameters)
{
  while(true)
  {
    BME_Refresh();
    ThermoCalc(st_ThermoPop.f32_Temperature, st_ThermoPop.f32_Pressure, st_ThermoPop.f32_RelativeHumidity);
    Serial.printf("T[°C]: %.2f | P[kPa]: %.2f | Phi[%%]: %.2f | h[kJ/kg]: %.2f | Rho[kg/m^3]: %.2f | Pw_sat[kPa]: %.2f \n",
                      st_ThermoPop.f32_Temperature,
                      st_ThermoPop.f32_Pressure,
                      st_ThermoPop.f32_RelativeHumidity,
                      st_ThermoPop.f32_Enthalpy,
                      st_ThermoPop.f32_Density,
                      st_ThermoPop.f32_PWsat);
    vTaskDelay(pdMS_TO_TICKS(def_Sensor_Rate));
  }
}

void Task_OLED_Drive(void *pvParameters)
{
  while(true)
  {
    snprintf(st_OLED_Buff.ca_line1,sizeof(st_OLED_Buff.ca_line1),"T[\xF7" "C]: %.2f",st_ThermoPop.f32_Temperature);
    snprintf(st_OLED_Buff.ca_line2,sizeof(st_OLED_Buff.ca_line2),"P[kPa]: %.2f",st_ThermoPop.f32_Pressure);
    snprintf(st_OLED_Buff.ca_line3,sizeof(st_OLED_Buff.ca_line3),"Phi[%%]: %.2f",st_ThermoPop.f32_RelativeHumidity);
    OledUpdate_Static(1,1,1);
    vTaskDelay(pdMS_TO_TICKS(def_Sensor_Rate));
  }
}


void setup()
{
  Serial.begin(115200);
  OledInitialize();
  oledclear();
  BME_Initialize();

  // pinMode(LED_INTERN, OUTPUT);

  xTaskCreateUniversal(Task_Sensor_Drive, "Task_Sensor_Drive", 3072, NULL, 2, NULL, 1);
  xTaskCreateUniversal(Task_OLED_Drive, "Task_OLED_Drive", 3072, NULL, 1, NULL, 1);
  xTaskCreateUniversal(vTaskMQTTTransmitter, "Task_MQTT", 4096, NULL, 2, NULL, 0);
}

void loop()
{
  
}

