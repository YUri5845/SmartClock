#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class DisplayManager {

public:
    DisplayManager();

    void begin();
    void showMessage(String message);   // Typing animation
    void showInstant(String message);   // Show immediately
    void showWeatherScreen(
        String date,
        String time,
        String condition
        );

private:

    // OLED
    static const int SCREEN_WIDTH = 128;
    static const int SCREEN_HEIGHT = 64;
    static const int OLED_SDA = 8;
    static const int OLED_SCL = 18;

    TwoWire _wire = TwoWire(0);
    Adafruit_SSD1306 _display;

    // Typing animation
    String _lastMessage = "";
    String _displayedMessage = "";

    int _charIndex = 0;

    unsigned long _lastCharTime = 0;
    const int _typingSpeed = 40;

    // Helpers
    int countLines(String text, int textSize);
    void drawWrappedText(String text, int textSize);
};

#endif