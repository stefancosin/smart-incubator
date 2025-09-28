#include "alarm.h"
#include "cooler.h"
#include "relay.h"
#include "dht11.h"
#include "lcd.h"
#include "step_motor.h"

#define LOW_TEMPERATURE 25
#define HIGH_TEMPERATURE 30
#define SECONDS_2 2000
#define SECONDS_5 5000
#define SECONDS_10 10000

float hum;
float temp;
unsigned long now;
unsigned long lastCheck = 0;
unsigned long lastCheckStepMotor = 0;

void setup() {
  /* Initialization */
  dht11Init();
  relayInit();
  alarmInit();
  coolerInit();
  lcdInit();
  stepMotorInit();

  lcdInitWrite();
  delay(SECONDS_5);
  lcdClear();
}

void loop() {
  /* 0 - Read the elapsed runtime */
  now = millis();

  if ((now - lastCheck) >= SECONDS_2) {
    lastCheck = now;
    /* 1 - Read temperature and humidity */
    readTemperatureAndHumidity(&hum, &temp);
    /* 2 - Check if the temperature and humidity values are valid */
    if(isTemperatureInvalid(temp) || isHumidityInvalid(hum)) {
      lcdSensorFaulttWrite();
      /* Restart the loop function */
      return;
    }
    /* 3 - Show the values to the lcd screen */
    lcdTemperatureWrite(temp);
    lcdHumidityWrite(hum);
    /* 4 - Temperature logic */
    if (temp >= LOW_TEMPERATURE && temp <= HIGH_TEMPERATURE) {
      /* Turn the relay off */
      relayOff();
      /* Turn the alarm off */
      alarmOff();
      /* Turn the cooler off */
      coolerOff();
    } else if (temp < LOW_TEMPERATURE) {
      /* Turn the relay on */
      relayOn();
      /* Turn the alarm on */
      alarmOn();
      /* Turn the cooler off */
      coolerOff();
    } else {
      /* Turn the relay off */
      relayOff();
      /* Turn the alarm on */
      alarmOn();
      /* Turn the cooler on */
      coolerOn();
    }
  }

  /* Start conveyor every 10 seconds */
  if ((now - lastCheckStepMotor) >= SECONDS_10) {
    lastCheckStepMotor = now;
    motorStepFlag = true;
  }
  conveyorTurnEggs180Degrees();
}
