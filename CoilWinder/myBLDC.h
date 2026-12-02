#include <Arduino.h>
#include <SimpleFOC.h>

class Winder{
  public:
    Winder() : motor(11), driver(18, 17, 16, 15), encoder(AS5048_SPI, 8){
      encoder.init();
      motor.linkSensor(&encoder);

      driver.voltage_power_supply = 11; 
      driver.init(); 
      motor.linkDriver(&driver);

      motor.voltage_limit = 11; 
      motor.controller = MotionControlType::velocity; 

      motor.init(); 
      motor.initFOC();
    }

    void countRads(){
      float angle = motor.shaft_angle;

      if((int)(angle/(2*3.141592)) != turns){
        turns++;
        Serial.println(turns);
      }
    }

    void rampUp(){
      float x =0.1; 
      while(true){
        if(time2-time1 > RAMPTIME){
          x += 0.1; 
          time1 = time2; 
        }
        motor.move(x);
        motor.loopFOC();
        time2 = millis(); 
        if(x >= SPEED){
          break;
        }
        vTaskDelay(1);
      }
    }

    void rampDown(){
      float x =SPEED; 
      while(true){
        if(time2-time1 > RAMPTIME){
          x -= 0.1; 
          time1 = time2; 
        }
        motor.move(x);
        motor.loopFOC();
        time2 = millis(); 
        if(x <= 0){
          break;
        }
        vTaskDelay(1);
      }
    }

    void runLoop(){
      switch(stopped){
        case 2:
          break;
        case 1:
          rampDown();
          stopped = 2; 
          break;
        case 0:
          motor.move(SPEED);
          motor.loopFOC();
          countRads(); 
          if(turns >= NUMOFTURNS){
            stopped = 1; 
          }
          break; 
      }
    }

  private:
    BLDCMotor motor;
    BLDCDriver3PWM driver; 
    MagneticSensorSPI encoder;
    int turns = 0; 

    int NUMOFTURNS = 1300; 
    int stopped = 0;

    unsigned long time1 = 0; 
    unsigned long time2 = 0; 

    int SPEED = 30; 
    int RAMPTIME = 30;
};