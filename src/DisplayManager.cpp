#include "DisplayManager.h"
#include <Fonts/FreeSansBold24pt7b.h>

DisplayManager::DisplayManager()
    : _display(SCREEN_WIDTH, SCREEN_HEIGHT, &_wire, -1) {
}

void DisplayManager::begin() {

    _wire.begin(OLED_SDA, OLED_SCL);

    if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed");

        while (true);
    }

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);
    _display.display();
}

int DisplayManager::countLines(String text, int textSize) {

    int charsPerLine = SCREEN_WIDTH / (6 * textSize);

    int lines = 1;
    int currentLen = 0;

    while (text.length()) {

        int space = text.indexOf(' ');
        String word;

        if (space == -1) {
            word = text;
            text = "";
        }
        else {
            word = text.substring(0, space);
            text.remove(0, space + 1);
        }

        int wordLen = word.length();

        if (wordLen > charsPerLine) {

            if (currentLen != 0) {
                lines++;
                currentLen = 0;
            }

            while (wordLen > charsPerLine) {
                lines++;
                wordLen -= charsPerLine;
            }

            currentLen = wordLen;
        }
        else {

            if (currentLen == 0)
                currentLen = wordLen;
            else if (currentLen + 1 + wordLen <= charsPerLine)
                currentLen += wordLen + 1;
            else {
                lines++;
                currentLen = wordLen;
            }
        }
    }

    return lines;
}

void DisplayManager::drawWrappedText(String text, int textSize) {

    _display.setTextSize(textSize);

    int charsPerLine = SCREEN_WIDTH / (6 * textSize);
    int lineHeight = 8 * textSize;

    int y = 0;

    String line = "";

    while (text.length()) {

        int space = text.indexOf(' ');
        String word;

        if (space == -1) {
            word = text;
            text = "";
        }
        else {
            word = text.substring(0, space);
            text.remove(0, space + 1);
        }

        if (word.length() > charsPerLine) {

            if (line.length()) {

                _display.setCursor(0, y);
                _display.print(line);

                y += lineHeight;
                line = "";
            }

            while (word.length() > charsPerLine) {

                _display.setCursor(0, y);
                _display.print(word.substring(0, charsPerLine));

                word.remove(0, charsPerLine);

                y += lineHeight;

                if (y >= SCREEN_HEIGHT)
                    return;
            }

            line = word;
        }
        else {

            if (line.length() == 0) {

                line = word;

            }
            else if ((line.length() + 1 + word.length()) <= charsPerLine) {

                line += " ";
                line += word;

            }
            else {

                _display.setCursor(0, y);
                _display.print(line);

                y += lineHeight;

                if (y >= SCREEN_HEIGHT)
                    return;

                line = word;
            }
        }
    }

    if (line.length() && y < SCREEN_HEIGHT) {

        _display.setCursor(0, y);
        _display.print(line);
    }
}

void DisplayManager::showMessage(String message) {

    // New message
    if (message != _lastMessage) {

        _lastMessage = message;
        _displayedMessage = "";
        _charIndex = 0;
    }

    // Typewriter animation
    if (millis() - _lastCharTime >= _typingSpeed &&
        _charIndex < _lastMessage.length()) {

        _displayedMessage += _lastMessage[_charIndex++];
        _lastCharTime = millis();
    }

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);

    if (_lastMessage.isEmpty()) {

        _display.setTextSize(1);
        _display.setCursor(18, 28);
        _display.println("No messages yet.");

        _display.display();
        return;
    }

    int fontSize = 4;

    while (fontSize > 1) {

        int lines = countLines(_lastMessage, fontSize);

        if (lines * (8 * fontSize) <= SCREEN_HEIGHT)
            break;

        fontSize--;
    }

    int charsPerLine = SCREEN_WIDTH / (6 * fontSize);

    if (countLines(_displayedMessage, fontSize) == 1 &&
        _displayedMessage.length() <= charsPerLine) {

        _display.setTextSize(fontSize);

        int16_t x1, y1;
        uint16_t w, h;

        _display.getTextBounds(
            _displayedMessage,
            0,
            0,
            &x1,
            &y1,
            &w,
            &h
        );

        int x = (SCREEN_WIDTH - w) / 2;
        int y = (SCREEN_HEIGHT - h) / 2;

        if (x < 0) x = 0;
        if (y < 0) y = 0;

        _display.setCursor(x, y);
        _display.print(_displayedMessage);
    }
    else {

        drawWrappedText(_displayedMessage, fontSize);
    }

    _display.display();
}

void DisplayManager::showInstant(String message) {

    _lastMessage = message;
    _displayedMessage = message;
    _charIndex = message.length();

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);

    _display.setTextSize(1);

    int16_t x1, y1;
    uint16_t w, h;

    _display.getTextBounds(message, 0, 0, &x1, &y1, &w, &h);

    int x = (SCREEN_WIDTH - w) / 2;
    int y = (SCREEN_HEIGHT - h) / 2;

    _display.setCursor(x, y);
    _display.print(message);

    _display.display();
}

void DisplayManager::showWeatherScreen(
    String date,
    String time,
    String condition
) {

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);

    // ------------------------
    // DATE (top)
    // ------------------------
    _display.setTextSize(1);

    int16_t x1, y1;
    uint16_t w, h;

    _display.getTextBounds(date, 0, 0, &x1, &y1, &w, &h);

    _display.setCursor((SCREEN_WIDTH - w) / 2, 0);
    _display.print(date);

    // ------------------------
// TIME (center)
// ------------------------

int space = time.indexOf(' ');

String hour = time.substring(0, space);
String ampm = time.substring(space + 1);

_display.setFont(&FreeSansBold24pt7b);

_display.getTextBounds(hour, 0, 0, &x1, &y1, &w, &h);

int hourX = (SCREEN_WIDTH - w) / 2 - x1;

// Large time
_display.setCursor(hourX, 42);
_display.print(hour);

// Restore default font
_display.setFont();
_display.setTextSize(1);

// Center AM/PM below the time
_display.getTextBounds(ampm, 0, 0, &x1, &y1, &w, &h);

_display.setCursor((SCREEN_WIDTH - w) / 2, 46);
_display.print(ampm);

    // ------------------------
    // WEATHER (bottom)
    // ------------------------

    _display.setTextSize(1);

    _display.getTextBounds(condition, 0, 0, &x1, &y1, &w, &h);

    _display.setCursor((SCREEN_WIDTH - w) / 2, 56);
    _display.print(condition);

    _display.display();
}