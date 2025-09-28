#ifndef STEP_MOTOR_H
#define STEP_MOTOR_H

#include <Arduino.h>
#include <stdbool.h>

#define STEP_MOTOR_IN_1 10
#define STEP_MOTOR_IN_2 11
#define STEP_MOTOR_IN_3 12
#define STEP_MOTOR_IN_4 13
#define DEGREES_180 2048
#define MS_1 1

extern boolean motorStepFlag;

void stepMotorInit();
void stepMotorChangeDirection(boolean direction);
void stepMotorCheckStep();
void stepMotorStart();
void stepMotorStop();
void conveyorTurnEggs180Degrees();
void conveyorTurnOff();

#endif
