#include "dht22.h"
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22

static DHT dht(DHTPIN, DHTTYPE);

void dht22_init() {
  dht.begin();
}

bool dht22_read(float &temperature, float &humidity) {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    return false;
  }
  return true;
}
