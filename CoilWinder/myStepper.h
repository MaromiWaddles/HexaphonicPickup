#include <Arduino.h>
#include <AccelStepper.h>



//Path class
class Path{
  public:
    //Constructor
    Path(int seed) : motor(AccelStepper::FULL4WIRE, 13, 12, 11, 10){
      randomSeed(seed);
      motor.setAcceleration(10000);
      motor.setMaxSpeed(300);
    }

    void SetUp(){
      motor.setMaxSpeed(20);
      motor.move(-setupMove);
      while (motor.distanceToGo() != 0) {
        motor.run();
      }
    }

    //Path for motor
    void Execute(){
      int x = random(30, 55);
      //middleSpeed = x*0.9; 

      switch(direction){
        case true:
          motor.move(MOVEMENT);
          motor.setMaxSpeed(x); 
          direction = !direction; 
          break;
        case false:
          motor.move(-MOVEMENT);
          motor.setMaxSpeed(x); 
          direction = !direction; 
          break;
      }
      
      while (motor.distanceToGo() != 0) {
        // if((motor.distanceToGo() <= MOVEMENT-7)&&(motor.distanceToGo() >= 7)){
        //   motor.setMaxSpeed(middleSpeed);
        // }
        motor.run();
      }
    }

  private:
    //Variables
    bool direction = false; 
    AccelStepper motor; 
    int MOVEMENT = 75;
    int setupMove = 35; 
    //float middleSpeed = 0; 
};
