#ifndef DHT22_H
#define DHT22_H

#include <Arduino.h>

void dht22_init();
bool dht22_read(float &temperature, float &humidity);

#endif
