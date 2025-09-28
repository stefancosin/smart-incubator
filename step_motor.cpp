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
            case 0:
                digitalWrite(STEP_MOTOR_IN_1, HIGH);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 1:
                digitalWrite(STEP_MOTOR_IN_1, HIGH);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 2:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 3:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, HIGH);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 4:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, LOW);
                break;
            case 5:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, HIGH);
                digitalWrite(STEP_MOTOR_IN_4, HIGH);
                break;
            case 6:
                digitalWrite(STEP_MOTOR_IN_1, LOW);
                digitalWrite(STEP_MOTOR_IN_2, LOW);
                digitalWrite(STEP_MOTOR_IN_3, LOW);
                digitalWrite(STEP_MOTOR_IN_4, HIGH);
                break;
            case 7:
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

void conveyorTurnEggs180Degrees() {
    if (motorStepFlag) {
        /* Check if enough time has passed since the last step */
        if ((millis() - motorLastStep) >= MS_1) {
            motorLastStep = millis();

            /* Execute one step */
            stepMotorStart();

            /* Update step index and direction */
            stepMotorChangeDirection(direction);
            stepMotorCheckStep();

            /* Count steps toward 180° rotation */
            motorStepCounter++;
            
            /* Check if full 180° rotation is completed */
            if (motorStepCounter >= DEGREES_180) {
                motorStepCounter = 0;
                motorStepFlag = false;
                stepMotorStop();
            }
        }
    }
}

void conveyorTurnOff() {
    stepMotorStop();
}
