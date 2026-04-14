#include <ESP32Servo.h>
#include <stdexcept>
#include <cmath>
class Leg {
public:
    //define initializer variables
    Servo hip;
    Servo knee;
    bool isLeft;
    int hipPin;
    int kneePin;

    //define length of leg sections (in cm)
    double upperLegLength = 4.0;
    double lowerLegLength = 4.0;
    double range = upperLegLength + lowerLegLength;

    //variables used to create smooth walking motion in lines from position startOfMoveX, startOfMoveY to desiredX, desiredY
    //it does this in time: timeToMove (in milliseconds)
    double currentX = 0;
    double currentY = 0;
    double desiredX = 0;
    double desiredY = 0;
    double moveStartX = 0;
    double moveStartY = 0;
    double stepX = 0;
    double stepY = 0;
    double timeToMove = 1000;

    //boolean that says whether the leg is at its desired position
    bool stopped = true;

    //creates a leg given a hip pin, knee pin, and whether it is a left or right leg
    Leg(int kneePinInitial, int hipPinInitial, bool isLeftInitial){
       hipPin = hipPinInitial;
       kneePin = kneePinInitial;
       isLeft = isLeftInitial;
    }

    void setup(){
      hip.setPeriodHertz(50);
      knee.setPeriodHertz(50);
      hip.attach(hipPin, 500, 2400);
      knee.attach(kneePin, 500, 2400);
      //start laying down
      if(isLeft){
        hip.write(180);
        knee.write(0);
      }else{
        hip.write(0);
        knee.write(180);
      }
      
    }

    //moves the foot of the leg to a given x and y position (in cm)
    //origin (0,0) is the center of the hip joint
    //x position is forward on the dog
    //y position is upward
    void goTo(double xPos,double yPos){
      //calculated distance from the hip to the foot given the x position and y position
      Serial.print("Going to ");
      Serial.print(xPos);
      Serial.print(", ");
      Serial.println(yPos);
      double hipFootDist = sqrt(pow(xPos, 2) + pow(yPos, 2));
      //checks to make sure foot can actually reach the requested position
      if(yPos > 0 or hipFootDist > range){
        Serial.println("ERROR");
        throw std::invalid_argument("Desired position is outside of the Leg's range");
      }
      //calculates and writes required angles in servos
      //currently assumes upper and lower leg are the same length
      double hipAngle = ((atan2(yPos, xPos)+2*M_PI - acos(hipFootDist/(2*lowerLegLength))) * (180.0 / M_PI)) - 180.0;
      double kneeAngle = acos(1-(pow(hipFootDist, 2))/(2*pow(lowerLegLength, 2)))* (180.0 / M_PI);
      Serial.print("Going to angle: ");
      Serial.print(hipAngle);
      Serial.print(", ");
      Serial.println(kneeAngle);
      if(isLeft){
        hipAngle = 180-hipAngle;
      }else{
        kneeAngle = 180-kneeAngle;
      }
      hipAngle = constrain(hipAngle, 0, 180); // Safety check for angle
      kneeAngle = constrain(kneeAngle, 0, 180); // Safety check for angle
      hip.write(hipAngle);
      knee.write(kneeAngle);
      currentX = xPos;
      currentY = yPos;
    }

    int updateRate = 20;//how often the angle is updated in milliseconds
    void goToSmoothly(double desiredXPos, double desiredYPos, double time){
      //travels to a point x, y in a straight line smoothly but stops the whole program
      double differenceX = desiredXPos - currentX;
      double differenceY = desiredYPos - currentY;
      int numOfPositions = time/updateRate;
      for(int i = 0; i < numOfPositions; i++){
        goTo(currentX+(differenceX/numOfPositions), currentY + (differenceY/numOfPositions));
        delay(updateRate);
      }
      goTo(desiredXPos, desiredYPos);
    }

    void commandTo(double desiredXInput, double desiredYInput, double timeToMoveInput){
      moveStartX = currentX;
      moveStartY = currentY;
      desiredX = desiredXInput;
      desiredY = desiredYInput;
      double moveDistanceX = desiredX-moveStartX;
      double moveDistanceY = desiredY-moveStartY;
      timeToMove = timeToMoveInput;
      int numOfPositions = timeToMove/updateRate;
      stepX = moveDistanceX/numOfPositions;
      stepY = moveDistanceY/numOfPositions;
      stopped = false;
    }
    
    void updatePosition(){
      if(currentX == desiredX and currentY == desiredY){
        stopped = true;
        return;
      }
      double commandX = currentX + stepX;
      double commandY =  currentY + stepY;
      if(abs(currentX-desiredX)< 2 * abs(stepX)){
        commandX = desiredX;
      }
      if(abs(currentY-desiredY)< 2 * abs(stepY)){
        commandY = desiredY;
      }
      goTo(commandX, commandY);
    }

    bool isStopped(){
      return stopped;
    }
    double getDesiredX(){
      return desiredX;
    }
    double getDesiredY(){
      return desiredY;
    }
};