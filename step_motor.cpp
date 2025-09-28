#include "step_motor.h"

int motorStep = 0;
unsigned int motorStepCounter = 0;
boolean direction = true;
boolean motorStepFlag = false;
unsigned long motorLastStep = 0;

void stepMotorInit() {
    pinMode(STEP_MOTOR_IN_1, OUTPUT);  
    pinMode(STEP_MOTOR_IN_2, OUTPUT);  
    pinMode(STEP_MOTOR_IN_3, OUTPUT);  
    pinMode(STEP_MOTOR_IN_4, OUTPUT);
}

void stepMotorChangeDirection(boolean direction) {
    if (direction == true) {
        motorStep++;
    } else {
        motorStep--;
    }
}

void stepMotorCheckStep() {
    if (motorStep > 7) { 
        motorStep = 0; 
    } else if (motorStep < 0) {
        motorStep = 7;
    }
}

void stepMotorStart() {
        switch (motorStep) {
            case 0:  // 1000
                digitalWrite(STEP_MOTOR_IN_1, HIGH);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 1:  // 1100
                digitalWrite(STEP_MOTOR_IN_1, HIGH);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 2:  // 0100
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 3:  // 0110
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 4:  // 0010
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 5:  // 0011
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, HIGH);
                break;
            case 6:  // 0001
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, HIGH);
                break;
            case 7:  // 1001
                digitalWrite(STEP_MOTOR_IN_1, HIGH);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, HIGH);
                break;
            default:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
        }
}

void stepMotorStop() {
    digitalWrite(STEP_MOTOR_IN_1, LOW);  
    digitalWrite(STEP_MOTOR_IN_2, LOW); 
    digitalWrite(STEP_MOTOR_IN_3, LOW); 
    digitalWrite(STEP_MOTOR_IN_4, LOW);
}
//
//void conveyorTurnEggs180Degrees() {
//    if (motorStepFlag == true) {
//        if (motorStepCounter <= DEGREES_180) {
//            stepMotorStart();
//            motorStepCounter++;
//        } else {
//            motorStepFlag = false;
//            motorStepCounter = 0;
//            conveyorTurnOff();
//        }
//    }
//}

void conveyorTurnEggs180Degrees() {
    if (motorStepFlag) {
        // Check if enough time has passed since the last step
        if ((millis() - motorLastStep) >= MS_1) {
            motorLastStep = millis();

            // Execute one step
            stepMotorStart();

            // Update step index and direction
            stepMotorChangeDirection(direction);
            stepMotorCheckStep();

            // Count steps toward 180° rotation
            motorStepCounter++;
            
            // Check if full 180° rotation is completed
            if (motorStepCounter >= DEGREES_180) {
                motorStepCounter = 0;      // Reset counter
                motorStepFlag = false;     // Reset flag
                stepMotorStop();           // Turn off all coils
            }
        }
    }
}

void conveyorTurnOff() {
    stepMotorStop();
}
