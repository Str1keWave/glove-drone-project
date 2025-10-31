#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>


//arm switch stuff
const int buttonPin2 = 38;  // Pin connected to the button
volatile bool buttonPressed = false;

void IRAM_ATTR handleButtonPress() {
  buttonPressed = true;
}


int analogPin = A2;

int button_input = 0;
bool arm_button = false;

int deadzone = 10;
  
Adafruit_BNO055 bno = Adafruit_BNO055(55);

// REPLACE WITH YOUR RECEIVER MAC Address
uint8_t broadcastAddress[] = {0x0C, 0x8B, 0x95, 0x93, 0x62, 0x34};

// Structure example to send data
// Must match the receiver structure
typedef struct struct_message {
  float a;
  float b;
  int c; //button input
  int d; //button input
 
} struct_message;

// Create a struct_message called myData
struct_message myData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {

}

const int buttonPin = 38;  // the number of the pushbutton pin
const int ledPin = 13;    // the number of the LED pin

int buttonState = 0;  // variable for reading the pushbutton status

void setup() {

  pinMode(buttonPin2, INPUT_PULLUP);  // Set button pin as input with internal pull-up resistor
  attachInterrupt(buttonPin, handleButtonPress, FALLING);  // Attach interrupt to button pin
    // initialize the LED pin as an output:
  pinMode(ledPin, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(buttonPin, INPUT);

  // Init Serial Monitor
  Serial.begin(115200);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;

  }

  if(!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while(1);
  }
    delay(1000);
 bno.setExtCrystalUse(true);

}
 
void loop() {

  if (buttonPressed) {
    Serial.println("arm triggered");  // Print "hi" to the serial console
    buttonPressed = false;  // Reset button press flag
    arm_button = !arm_button;
  }


  if (arm_button){
   digitalWrite(ledPin, HIGH);
   myData.d = 1;
  }
  else{
    digitalWrite(ledPin, LOW);
    myData.d = 0;
  }


 button_input = analogRead(analogPin);

//  Serial.println(button_input);

 imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  float pitch = euler.y(); // Use pitch for forward/backward tilt
  float yaw = euler.z(); // Use yaw for left/right control

  // Constrain pitch within -75 to 75 degrees to avoid rolling back issue
  float effectivePitch = constrain(pitch, -75, 75);
  // Map the effective pitch to a control value from 0 to 100
  float controlPitch = map(effectivePitch, -75, 75, 100, 0);

  // For yaw, we expect it to be more stable across its range, but still map effectively
  // Assuming yaw ranges from -180 to 180 degrees
  float controlYaw = map(yaw, -75, 75, 0, 100);
  // Constrain to ensure it stays within the expected range
  controlYaw = constrain(controlYaw, 0, 100);

  if (controlYaw < 50 + deadzone && controlYaw > 50 - deadzone){
    controlYaw = 50;
  }
  if (controlPitch < 50 + deadzone && controlPitch > 50 - deadzone){
    controlPitch = 50;
  }

  if (controlYaw == 100 || controlYaw == 0){

    controlYaw = 50;
  }
// Print pitch and yaw
  Serial.print("x_stick_value: ");
  Serial.print(controlPitch);
  Serial.print("\ty_stick_value: ");
  Serial.println(controlYaw);
  Serial.println("\tButton: ");
  Serial.println(button_input);

if (!arm_button){
  myData.a = controlYaw;
  myData.b = controlPitch;
  myData.c = button_input;
}
else {
  myData.a = 50;
  myData.b = 50;
  myData.c = button_input;
}
  // Send message via ESP-NOW 
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
 

  //my LED




   

  //the thing's delay
 
}


