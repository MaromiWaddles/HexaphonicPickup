#include "myBLDC.h"
#include "myStepper.h"

TaskHandle_t stepperTask; 
TaskHandle_t motorTask;

void StepperTask(void *pvParameters){
  Path stepper(747); 
  stepper.SetUp(); 

  for(;;){
    stepper.Execute();
    vTaskDelay(1);
  }
}

void MotorTask(void *pvParameters){
  Winder motor;

  motor.rampUp();
  for(;;){
    motor.runLoop();
    vTaskDelay(1);
  }
}

void WaitForSerialInput() {
  //wait for it to be ready
  while(!Serial);

  //Stay stuck in loop until key has been pressed
  while (true) {
    Serial.println("Press any key to start...");
    if (Serial.available()) {
      //If there is input it then reads the input and breaks out
      //of holding pattern 
      while (Serial.available()){
        Serial.read();
      }
      break; 
    }
    vTaskDelay(1000); 
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(1000);

  WaitForSerialInput();

  xTaskCreatePinnedToCore(
    MotorTask,
    "Winder",
    4096,
    NULL,
    1,
    &motorTask,
    0
  );

  xTaskCreatePinnedToCore(
    StepperTask,
    "Stepper",
    4096,
    NULL,
    1,
    &stepperTask,
    1
  );
}

void loop() {

}