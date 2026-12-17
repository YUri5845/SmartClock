#ifndef TELEGRAMBOT_H
#define TELEGRAMBOT_H

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

class TelegramBot {
public:
    TelegramBot(const char* botToken, const char* chatId);
    bool hasNewMessage();
    void begin();
    void handleMessages();

    // Returns the latest Telegram message received
    String getLatestMessage();

private:
    const char* _botToken;
    const char* _chatId;
    bool _newMessage = false;
    WiFiClientSecure _client;
    UniversalTelegramBot* _bot;

    int _botRequestDelay = 1000;
    unsigned long _lastTimeBotRan = 0;

    int _relayPin = -1;

    // Stores the latest Telegram message
    String _latestMessage = "";

    void processNewMessages(int numNewMessages);
};

#endif