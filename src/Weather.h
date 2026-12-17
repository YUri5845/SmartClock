#ifndef WEATHER_H
#define WEATHER_H

#include <Arduino.h>

struct WeatherData {
    String location;
    float temperature;
    String condition;
};

WeatherData getWeather();

#endif