#ifndef MQTT_H
#define MQTT_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <stdio.h>
#include "global_vars.h"

extern void vTaskMQTTTransmitter(void *pvParameters);

#endif