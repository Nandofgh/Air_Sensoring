// http://localhost:1880 --> Link to the Node RED dashboard

#include "MQTT.h"

// Initialize the clients
static WiFiClient ethClient;
static PubSubClient mqttClient(ethClient);

// Local buffer for the JSON payload
static char ca_json_payload[256];


// Set the MQTT connection to the Broker's IPv4 and port
void MQTT_Initialize(void)
{
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}


// Function to keep the Wi-Fi and MQTT connection active (reconnect after a disconnection)
static void inline Mqtt_Maintain_Connection(void)
{
    // 1. Wi-Fi connection
    if (WiFi.status() != WL_CONNECTED)
    {
        WiFi.mode(WIFI_STA); // Makes sure the ESP32 is only a client
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        
        while (WiFi.status() != WL_CONNECTED)
        {
            Serial.println("Connecting to Wi-Fi...");
            vTaskDelay(pdMS_TO_TICKS(500));
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println("Wi-Fi Connected !");
        }
    }

    // 2. MQTT connection
    if (!mqttClient.connected())
    {
        // Tries to connect using the ESP32s MAC address
        String clientId = "ESP32Client-" + WiFi.macAddress();
        
        Serial.println("Attempting MQTT connection...");
        if (mqttClient.connect(clientId.c_str()))
        {
            Serial.println("MQTT Connected !");
        }
        else
        {
            // Prints error codes for diagnostics
            Serial.print("MQTT Connection Failed, rc = ");
            Serial.println(mqttClient.state()); 
            
            // Forces disconnection to clear any error state
            mqttClient.disconnect(); 
        }
    }
}


// Task responsible for the MQTT communication with the broker
void vTaskMQTTTransmitter(void *pvParameters)
{
    MQTT_Initialize();
    
    while(true)
    {
        // Makes sure the connection is ON, otherwise the task is blocked in a loop of reconnection
        Mqtt_Maintain_Connection();
        
        // Keeps the internal MQTT loop ON (ping/pong, keep-alive)
        mqttClient.loop();

        // Packs every thermodynamic property in a JSON payload
        snprintf(ca_json_payload, sizeof(ca_json_payload),
                 "{\"temp\":%.2f,\"press\":%.2f,\"hum\":%.2f,\"enthalpy\":%.2f,\"density\":%.2f, \"PWsat\":%.2f}",
                 st_ThermoPop.f32_Temperature,
                 st_ThermoPop.f32_Pressure,
                 st_ThermoPop.f32_RelativeHumidity,
                 st_ThermoPop.f32_Enthalpy,
                 st_ThermoPop.f32_Density,
                st_ThermoPop.f32_PWsat);

        // Publishes the JSON string on the proper topic
        mqttClient.publish(MQTT_TOPIC_DATA, ca_json_payload);

        // Sends the payload at a specific rate. In this case we use the same as the sensor
        vTaskDelay(pdMS_TO_TICKS(def_Sensor_Rate));
    }
}
