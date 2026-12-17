#include "TimeAPI.h"

#include <WiFi.h>
#include <time.h>

const long gmtOffset_sec = 8 * 3600;      // Philippines UTC+8
const int daylightOffset_sec = 0;

void initTime() {

    configTime(
        gmtOffset_sec,
        daylightOffset_sec,
        "pool.ntp.org",
        "time.nist.gov"
    );

    Serial.println("Synchronizing time...");

    struct tm timeinfo;

    while (!getLocalTime(&timeinfo)) {
        Serial.print(".");
        delay(500);
    }

    Serial.println("\nTime synchronized!");
}

TimeData getTime() {

    TimeData data;

    struct tm timeinfo;

    if (!getLocalTime(&timeinfo)) {

        data.time = "--:--";
        data.date = "--";

        return data;
    }

    char timeBuffer[12];
    char dateBuffer[24];

    // 12-hour format
    strftime(timeBuffer, sizeof(timeBuffer), "%I:%M %p", &timeinfo);

    // Example: Aug 01, 2026
    strftime(dateBuffer, sizeof(dateBuffer), "%b %d, %Y", &timeinfo);

    data.time = String(timeBuffer);
    data.date = String(dateBuffer);

    return data;
}