#include <dummy.h>

#include <ESP32Servo.h>
#include <cmath>
#include "Leg.h"
#include <Bluepad32.h>

const uint8_t maxGamepads = 1;
GamepadPtr myGamepads[maxGamepads];

const int servoCount = 8;
//Legs defined with knee pin, hip pin, whether they are on the left side of the dog or not
Leg backRightLeg(12, 14, false);
Leg backLeftLeg(27, 26, true);
Leg frontRightLeg(25, 33, false);
Leg frontLeftLeg(32, 13, true);

//walking control code
bool walking = false;
bool isReverse = false;

  // This callback gets called any time a new gamepad is connected.
  // Up to 4 gamepads can be connected at the same time.
void onConnectedGamepad(GamepadPtr gp) {
  bool foundEmptySlot = false;
  for (int i = 0; i < maxGamepads; i++) {
    if (myGamepads[i] == nullptr) {
      Serial.printf("CALLBACK: Gamepad is connected, index=%d\n", i);
      // Additionally, you can get certain gamepad properties like:
      // Model, VID, PID, BTAddr, flags, etc.
      GamepadProperties properties = gp->getProperties();
      Serial.printf("Gamepad model: %s, VID=0x%04x, PID=0x%04x\n",
                    gp->getModelName().c_str(), properties.vendor_id,
                    properties.product_id);
      myGamepads[i] = gp;
      foundEmptySlot = true;
      break;
    }
  }
  if (!foundEmptySlot) {
    Serial.println(
        "CALLBACK: Gamepad connected, but could not found empty slot");
  }
}

void onDisconnectedGamepad(GamepadPtr gp) {
    bool foundGamepad = false;

    for (int i = 0; i < maxGamepads; i++) {
      if (myGamepads[i] == gp) {
        Serial.printf("CALLBACK: Gamepad is disconnected from index=%d\n", i);
        myGamepads[i] = nullptr;
        foundGamepad = true;
        break;
      }
    }

    if (!foundGamepad) {
      Serial.println(
          "CALLBACK: Gamepad disconnected, but not found in myGamepads");
    }
  }

  //View Gamepad State (axis, button press, etc.)
  void GamepadState() {
    for (int i = 0; i < maxGamepads; i++) {
      GamepadPtr myGamepad = myGamepads[i];
        if (myGamepad && myGamepad->isConnected()) {
        Serial.printf(
                "idx=%d, dpad: 0x%02x, buttons: 0x%04x, axis L: %4d, %4d, axis R: "
                "%4d, %4d, brake: %4d, throttle: %4d, misc: 0x%02x, gyro x:%6d y:%6d "
                "z:%6d, accel x:%6d y:%6d z:%6d\n",
                i,                        // Gamepad Index
                myGamepad->dpad(),        // DPAD
                myGamepad->buttons(),     // bitmask of pressed buttons
                myGamepad->axisX(),       // (-511 - 512) left X Axis
                myGamepad->axisY(),       // (-511 - 512) left Y axis
                myGamepad->axisRX(),      // (-511 - 512) right X axis
                myGamepad->axisRY(),      // (-511 - 512) right Y axis
                myGamepad->brake(),       // (0 - 1023): brake button
                myGamepad->throttle(),    // (0 - 1023): throttle (AKA gas) button
                myGamepad->miscButtons(), // bitmak of pressed "misc" buttons
                myGamepad->gyroX(),       // Gyro X
                myGamepad->gyroY(),       // Gyro Y
                myGamepad->gyroZ(),       // Gyro Z
                myGamepad->accelX(),      // Accelerometer X
                myGamepad->accelY(),      // Accelerometer Y
                myGamepad->accelZ()       // Accelerometer Z
            );
          }
      }
  }

void controlDog(){
  GamepadPtr myGamepad = myGamepads[0];
  if (myGamepad && myGamepad->isConnected()) {
    int axisY = myGamepad->axisY();
    if (axisY < -60) {
      // Forward
      walking = true;
      isReverse = false;
    } 
    else if (axisY > 60) {
      //Reverse
      walking = true;
      isReverse = true;
    }
    else{
      walking = false;
    }
  }
}

void walk(){
  //non offset steps
  if(!isReverse){
    if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == -4*sqrt(2)+1 and frontRightLeg.getDesiredY() == -4*sqrt(2)){
      frontRightLeg.commandTo(0,-4*sqrt(2)+1, 150);
      backLeftLeg.commandTo(0,-4*sqrt(2)+1, 150);

      frontLeftLeg.commandTo(0,-4*sqrt(2), 150);
      backRightLeg.commandTo(0,-4*sqrt(2), 300);
    }else if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == 0 and frontRightLeg.getDesiredY() == -4*sqrt(2)+1){
      frontRightLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
      backLeftLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
      backRightLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
    }else if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == 4*sqrt(2)-1 and frontRightLeg.getDesiredY() == -4*sqrt(2)){
      frontRightLeg.commandTo(0,-4*sqrt(2), 150);
      backLeftLeg.commandTo(0,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(0,-4*sqrt(2)+1, 150);
      backRightLeg.commandTo(0,-4*sqrt(2)+1, 150);
    }else if(frontRightLeg.isStopped()){
      frontRightLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
      backLeftLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
      backRightLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
    }
  }else{
    if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == -4*sqrt(2)+1 and frontRightLeg.getDesiredY() == -4*sqrt(2)){
      frontRightLeg.commandTo(0,-4*sqrt(2)+1, 150);
      backLeftLeg.commandTo(0,-4*sqrt(2)+1, 150);

      frontLeftLeg.commandTo(0,-4*sqrt(2), 150);
      backRightLeg.commandTo(0,-4*sqrt(2), 300);
    }else if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == 0 and frontRightLeg.getDesiredY() == -4*sqrt(2)+1){
      frontRightLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
      backLeftLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
      backRightLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
    }else if(frontRightLeg.isStopped() and frontRightLeg.getDesiredX() == 4*sqrt(2)-1 and frontRightLeg.getDesiredY() == -4*sqrt(2)){
      frontRightLeg.commandTo(0,-4*sqrt(2), 150);
      backLeftLeg.commandTo(0,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(0,-4*sqrt(2)+1, 150);
      backRightLeg.commandTo(0,-4*sqrt(2)+1, 150);
    }else if(frontRightLeg.isStopped()){
      frontRightLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);
      backLeftLeg.commandTo(4*sqrt(2)-1,-4*sqrt(2), 150);

      frontLeftLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
      backRightLeg.commandTo(-4*sqrt(2)+1,-4*sqrt(2), 150);
    }
  }
  
}

void setup() {
  Serial.begin(115200);
  Serial.printf("Firmware: %s\n", BP32.firmwareVersion());
  const uint8_t *addr = BP32.localBdAddress();
  Serial.printf("BD Addr: %2X:%2X:%2X:%2X:%2X:%2X\n", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);

  // Setup the Bluepad32 callbacks
  BP32.setup(&onConnectedGamepad, &onDisconnectedGamepad);
  
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  //set up all legs(should start seated)
  frontLeftLeg.setup();
  backLeftLeg.setup();
  frontRightLeg.setup();
  backRightLeg.setup();
  BP32.forgetBluetoothKeys();
  Serial.println("System Ready.");
}


void loop() {
  BP32.update();
  controlDog();
  if(walking){
    walk();
  }

  int buttonState = digitalRead(0);
  if (buttonState == LOW and not walking) {
    Serial.println("Button Pressed!");
    delay(1000);
    walking = true;
  }
  if (Serial.available() > 0) {
    int index = Serial.parseInt(); // Read the number on the serial monitor
    if(index == 1){
      Serial.println("Walking");
      walking = true;
    }else if(index == 2){
      Serial.println("Stopping");
      walking = false;
    }
  }

  //smooth walking
  frontLeftLeg.updatePosition();
  backLeftLeg.updatePosition();
  frontRightLeg.updatePosition();
  backRightLeg.updatePosition();
  delay(20);
}