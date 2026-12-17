#include <Arduino.h>
#include <WiFi.h>

#include "TelegramBot.h"
#include "DisplayManager.h"
#include "Weather.h"
#include "TimeAPI.h"

// WiFi
const char* ssid = "EVELYN";
const char* password = "Evelyn3550";

// Telegram
const char* BOT_TOKEN = "8501917770:AAHkfUosnA63-A74ASO64tDbbTCIZuZ1mxE";
const char* CHAT_ID   = "6596651305";

// Button
const int BUTTON_PIN = 4;

// Button interrupt
volatile bool buttonPressed = false;

void IRAM_ATTR buttonISR() {
    buttonPressed = true;
}

// Auto return to weather after 5 minutes
unsigned long telegramScreenStart = 0;
const unsigned long TELEGRAM_SCREEN_TIMEOUT = 300000;

// Objects
TelegramBot telegramBot(BOT_TOKEN, CHAT_ID);
DisplayManager display;

// Display modes
enum DisplayMode {
    WEATHER,
    TELEGRAM
};

DisplayMode currentScreen = WEATHER;

// Weather
WeatherData weather;

unsigned long lastWeatherUpdate = 0;
const unsigned long WEATHER_INTERVAL = 600000;   // 10 minutes

void setup() {

    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

    display.begin();
    display.showInstant("Connecting...");

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi Connected!");

    display.showInstant("WiFi Connected!");

    // Synchronize time
    initTime();

    telegramBot.begin();

    // Get weather
    weather = getWeather();
    lastWeatherUpdate = millis();

    currentScreen = WEATHER;

    delay(1000);
}

void loop() {

    telegramBot.handleMessages();

    // Update weather every 10 minutes
    if (millis() - lastWeatherUpdate >= WEATHER_INTERVAL) {

        weather = getWeather();
        lastWeatherUpdate = millis();
    }

    // Current time
    TimeData now = getTime();

    // Auto switch to Telegram
    if (telegramBot.hasNewMessage()) {

        currentScreen = TELEGRAM;
        telegramScreenStart = millis();
    }

    // Button
    if (buttonPressed) {

        buttonPressed = false;

        Serial.println("Button Pressed!");

        if (currentScreen == WEATHER) {

            currentScreen = TELEGRAM;
            telegramScreenStart = millis();

        } else {

            currentScreen = WEATHER;
        }
    }

    // Return to weather after timeout
    if (currentScreen == TELEGRAM &&
        millis() - telegramScreenStart >= TELEGRAM_SCREEN_TIMEOUT) {

        currentScreen = WEATHER;

        Serial.println("Returning to Weather...");
    }

    // Display
    // Display
if (currentScreen == WEATHER) {

    display.showWeatherScreen(
        now.date,
        now.time,
        weather.condition
    );

} else {

    display.showMessage(
        telegramBot.getLatestMessage()
    );
}
}