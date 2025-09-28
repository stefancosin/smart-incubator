#ifndef DHT11_H
#define DHT11_H

#include <Arduino.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11

void dht11Init();
void readTemperatureAndHumidity(float* humidity, float* temperature);
bool isTemperatureInvalid(float temperature);
bool isHumidityInvalid(float humidity);

#endif
