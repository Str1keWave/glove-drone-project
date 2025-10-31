
#include <Adafruit_MCP4728.h>
#include <Wire.h>
#include <esp_now.h>
#include <WiFi.h>

Adafruit_MCP4728 mcp;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
    float a;
    float b;
} struct_message;

// Create a struct_message called myData
struct_message myData;


// Define the maximum voltage for each channel
const float maxVoltageA = 3.3;
const float maxVoltageB = 2.92; // close-ish enough
const float maxVoltageC = 3.21; //close enough
const float maxVoltageD = 3.28;

// Define the percentage (0-100) for each channel
float percentA = 50; // Red
float percentB = 100; // Yellow
float percentC = 0; // Green
float percentD = 100; // Blue

// callback function that will be executed when data is received
void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));

}

// Function to convert percentage to DAC value
int percentToDacValue(float percent, float maxVoltage) {
  const int maxDacValue = 4095; // 12-bit DAC
  float voltage = (percent / 100.0) * maxVoltage;
  return (int)(voltage / 3.3 * maxDacValue);
}

void setup(void) {
  Serial.begin(115200);

    // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

// Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  delay(1000); // Will pause Zero, Leonardo, etc., until serial console opens
  Serial.println("Adafruit MCP4728 test!");

  // Try to initialize!
  if (!mcp.begin()) {
    Serial.println("Failed to find MCP4728 chip");
    while (1) {
      delay(10);
    }
  }

  // Set the DAC values for each channel
  mcp.setChannelValue(MCP4728_CHANNEL_A, percentToDacValue(percentA, maxVoltageA));
  mcp.setChannelValue(MCP4728_CHANNEL_B, percentToDacValue(percentB, maxVoltageB));
  mcp.setChannelValue(MCP4728_CHANNEL_C, percentToDacValue(percentC, maxVoltageC));
  mcp.setChannelValue(MCP4728_CHANNEL_D, percentToDacValue(percentD, maxVoltageD));

   // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() { 
  float x_stick_value = myData.a/2 + 50;
float y_stick_value = myData.b/2 + 50;
if (x_stick_value > 100){
  x_stick_value = 100;
}
if (x_stick_value < 0){
  x_stick_value = 0;
}
if (y_stick_value > 100){
  y_stick_value = 100;
}
if (y_stick_value < 0){
  y_stick_value = 0;
}

Serial.print("X stick value:");
Serial.println(x_stick_value);
Serial.print("Y Stick value:");
Serial.println(y_stick_value);
delay(20);
}