#include "TelegramBot.h"
#include <Arduino.h>

TelegramBot::TelegramBot(const char* botToken, const char* chatId)
    : _botToken(botToken), _chatId(chatId) {
    _bot = new UniversalTelegramBot(_botToken, _client);
}

void TelegramBot::begin() {
    _client.setInsecure();
    _client.setTimeout(1000);   // Reduce blocking time
    Serial.println("Telegram Note Display Ready");
}

void TelegramBot::handleMessages() {

    if (millis() > _lastTimeBotRan + _botRequestDelay) {

        int numNewMessages = _bot->getUpdates(_bot->last_message_received + 1);

        while (numNewMessages) {
            processNewMessages(numNewMessages);
            numNewMessages = _bot->getUpdates(_bot->last_message_received + 1);
        }

        _lastTimeBotRan = millis();
    }
}

void TelegramBot::processNewMessages(int numNewMessages) {

    for (int i = 0; i < numNewMessages; i++) {

        // Save the latest message
        _latestMessage = _bot->messages[i].text;

        // Flag that a new message has arrived
        _newMessage = true;

        Serial.print("Latest Message: ");
        Serial.println(_latestMessage);

        // Reply when the user starts the bot
        if (_latestMessage == "/start") {

            _bot->sendMessage(
                _chatId,
                "📝 Telegram Note Display\n\n"
                "Send me any message and it will appear on the OLED.\n"
                "The OLED always shows the latest message received.",
                ""
            );
        }
    }
}

String TelegramBot::getLatestMessage() {
    return _latestMessage;
}

bool TelegramBot::hasNewMessage() {

    if (_newMessage) {
        _newMessage = false;
        return true;
    }

    return false;
}