/**
 * Simple Write.
 *
 * Check if the mouse is over a rectangle and writes the status to the serial port.
 * This example works with the Wiring / Arduino program that follows below.
 */


import processing.serial.*;

Serial myPort;  // Create object from Serial class
int val;        // Data received from the serial port

void setup()
{
  size(200, 200);
  // I know that the first port in the serial list on my mac
  // is always my  FTDI adaptor, so I open Serial.list()[0].
  // On Windows machines, this generally opens COM1.
  // Open whatever port is the one you're using.
  String portName = Serial.list()[1];
  myPort = new Serial(this, portName, 115200);
  println(Serial.list());
}
int KEYQ = 0;
int KEYE = 0;
int KEYW = 0;
int KEYA = 0;
int KEYS = 0;
int KEYD = 0;

int SQUARESTATE;

public void keyPressed() {
 if (key == 'q') {
    Checkq();
  }
   if (key == 'e') {
    Checke();
  }
  if (key == 'w') {
    Checkw();
  }
   if (key == 'a') {
    Checka();
  }
   if (key == 's') {
    Checks();
  }
   if (key == 'd') {
    Checkd();
  }
  
  
  
}

public void keyReleased() {
  if (key == 'w') {
    ReleaseW();
  }
  
   if (key == 'a') {
     ReleaseA();
  }
  
   if (key == 's') {
      ReleaseS();
  }
  
   if (key == 'd') {
   ReleaseD();
  }
  
   if (key == 'q') {
  ReleaseQ();
  }
  
   if (key == 'e') {
  ReleaseE();
  }




     
}

public int ReleaseQ() {
  KEYQ = 0;

  return KEYQ;
}
public int ReleaseE() {
  KEYE = 0;

  return KEYE;
}
public int ReleaseW() {
  KEYW = 0;

  return KEYW;
}
public int ReleaseA() {
  KEYA = 0;

  return KEYA;
}
public int ReleaseS() {
  KEYS = 0;

  return KEYS;
}
public int ReleaseD() {
  KEYD = 0;

  return KEYD;
}



public int Checkq() {

  KEYQ = 1;

  return KEYQ;
}

public int Checke() {

  KEYE = 1;

  return KEYE;
}

public int Checkw() {

  KEYW = 1;

  return KEYW;
}
public int Checka() {

  KEYA = 1;

  return KEYA;
}

public int Checks() {

  KEYS = 1;

  return KEYS;
}

public int Checkd() {

  KEYD = 1;

  return KEYD;
}


public int CheckSquare() {

  SQUARESTATE = 1;

  return SQUARESTATE;
}

public int CheckSquare2() {

  SQUARESTATE = 0;

  return SQUARESTATE;
}







public void Check2() {
if (KEYQ == 1 && KEYE == 0){
  myPort.write('Q');
  } else 
  if (KEYE == 1 && KEYQ == 0){
  
  myPort.write('E');
  } 
  else 
  if (KEYW == 1 && KEYA == 0 && KEYS == 0 && KEYD == 0 || SQUARESTATE == 1 ) {
    myPort.write('W');
  } else if (KEYA == 1 && KEYW == 0 && KEYS == 0 && KEYD == 0){
  
  myPort.write('A');
  } else if (KEYS == 1 && KEYA == 0 && KEYW == 0 && KEYD == 0){
  
  myPort.write('S');
  } else if (KEYD == 1 && KEYA == 0 && KEYS == 0 && KEYW == 0){
  
  myPort.write('D');
  } else 
  
  
  
  if (KEYA == 1 && KEYW == 1 && KEYS == 0 && KEYD == 0){
  
  myPort.write('2');
  } else 
  
  
   if (KEYW == 1 && KEYD == 1 && KEYS == 0 && KEYA == 0){
  
  myPort.write('1');
  } else 
  
   if (KEYD == 1 && KEYS == 1 && KEYA == 0 && KEYW == 0){
  
  myPort.write('3');
  } else 
  
   if (KEYA == 1 && KEYS == 1 && KEYW == 0 && KEYD == 0){
  
  myPort.write('4');
  } else 
  
  
  
  
  
  
  myPort.write('L');
}







void draw() {
  background(255);
  if (mouseOverRect() == true) {  // If mouse is over square,
    fill(204);                    // change color and

    CheckSquare();

    // send an H to indicate mouse is over square
  } else {                        // If mouse is not over square,
    fill(0);                      // change color and

    CheckSquare2();


    // send an L otherwise
  }
  rect(50, 50, 100, 100);         // Draw a square
  Check2();
}

boolean mouseOverRect() { // Test if mouse is over square
  return ((mouseX >= 50) && (mouseX <= 150) && (mouseY >= 50) && (mouseY <= 150));
}


/*
  // Wiring/Arduino code:
 // Read data from the serial and turn ON or OFF a light depending on the value
 
 char val; // Data received from the serial port
 int ledPin = 4; // Set the pin to digital I/O 4
 
 void setup() {
 pinMode(ledPin, OUTPUT); // Set pin as OUTPUT
 Serial.begin(9600); // Start serial communication at 9600 bps
 }
 
 void loop() {
 while (Serial.available()) { // If data is available to read,
 val = Serial.read(); // read it and store it in val
 }
 if (val == 'H') { // If H was received
 digitalWrite(ledPin, HIGH); // turn the LED on
 } else {
 digitalWrite(ledPin, LOW); // Otherwise turn it OFF
 }
 delay(100); // Wait 100 milliseconds for next reading
 }
 
 */
