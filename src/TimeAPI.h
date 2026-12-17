#ifndef TIMEAPI_H
#define TIMEAPI_H

#include <Arduino.h>

struct TimeData {
    String time;
    String date;
};

void initTime();
TimeData getTime();

#endif