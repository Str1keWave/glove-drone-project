
#include <Adafruit_MCP4728.h>
#include <Wire.h>
#include <esp_now.h>
#include <WiFi.h>

bool button_pushed = false;
Adafruit_MCP4728 mcp;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
    float a;
    float b;
    int c;
    int d;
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
float percentB = 0; // Yellow
float percentC = 50; // Green
float percentD = 50; // Blue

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

if (myData.c > 0){
  button_pushed = true;
}else{
  button_pushed = false;
}

// Serial.println(button_pushed);

float x_stick_value = myData.b;
float y_stick_value = myData.a;



//Set channels C and D to those 0-100 values

//logic if hand open
if (!button_pushed){
percentA = 50; // throttle
percentB = x_stick_value; //left - right
percentC = y_stick_value; // forward - backward
percentD = 100; //alt hold toggle

}else{ //logic if hand is closed

percentA = y_stick_value;
percentB = 50;
percentC = 50;
percentD = 0; //alt hold toggle
}

//reference:
// if (!button_pushed){
// percentA = 100; //alt hold toggle
// percentB = 50;
// percentC = x_stick_value; // Green
// percentD =  y_stick_value; // Blue

// }else{ //logic if hand is closed

// percentA = 0; //alt hold toggle
// percentB = y_stick_value;
// percentC = 50; // Green
// percentD = 50; // Blue
// }


// printing voltages for debug

if (myData.d == 1){
  percentA = 0;
}

Serial.print("X stick value: ");
Serial.print(percentC);
Serial.print(" X Voltage: ");
Serial.print(percentToDacValue(percentC, maxVoltageC));
Serial.print("Y Stick value: ");
Serial.print(percentD);
Serial.print(" Y Voltage: ");
Serial.print(percentToDacValue(percentD, maxVoltageD));
Serial.println(" ");

 // Set the DAC values for each channel based on the new values from glove


  mcp.setChannelValue(MCP4728_CHANNEL_A, percentToDacValue(percentA, maxVoltageA));
  mcp.setChannelValue(MCP4728_CHANNEL_B, percentToDacValue(percentB, maxVoltageB));
  mcp.setChannelValue(MCP4728_CHANNEL_C, percentToDacValue(percentC, maxVoltageC));
  mcp.setChannelValue(MCP4728_CHANNEL_D, percentToDacValue(percentD, maxVoltageD));

  
delay(20);
}