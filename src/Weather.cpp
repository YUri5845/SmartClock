#include "Weather.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// OpenWeatherMap settings
static const String apiKey = "49dc14a9d25cad730340283e51c94d06";
static const String city = "Meycauayan";
static const String country = "PH";

WeatherData getWeather() {

    WeatherData data;

    // Default values
    data.location = "Meycauayan";
    data.temperature = 0.0;
    data.condition = "No Data";

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi Disconnected!");
        data.condition = "No WiFi";
        return data;
    }

    HTTPClient http;

    String url =
        "https://api.openweathermap.org/data/2.5/weather?q=" +
        city + "," + country +
        "&units=metric&appid=" + apiKey;

    http.begin(url);

    int httpCode = http.GET();

    if (httpCode > 0) {

        String payload = http.getString();

        JsonDocument doc;

        DeserializationError error = deserializeJson(doc, payload);

        if (!error) {

            String weather = doc["weather"][0]["main"];
            String description = doc["weather"][0]["description"];

            String displayWeather = description;

            // Clear
            if (description == "clear sky")
                displayWeather = "Sunny";

            // Clouds
            else if (description == "few clouds")
                displayWeather = "Partly Cloudy";
            else if (description == "scattered clouds")
                displayWeather = "Cloudy";
            else if (description == "broken clouds")
                displayWeather = "Cloudy";
            else if (description == "overcast clouds")
                displayWeather = "Cloudy";

            // Rain
            else if (description == "light rain")
                displayWeather = "Light Rain";
            else if (description == "moderate rain")
                displayWeather = "Rainy";
            else if (description == "heavy intensity rain")
                displayWeather = "Heavy Rain";

            // Thunderstorm
            else if (weather == "Thunderstorm")
                displayWeather = "Thunderstorm";

            // Drizzle
            else if (weather == "Drizzle")
                displayWeather = "Drizzle";

            // Fog
            else if (weather == "Mist" ||
                     weather == "Fog" ||
                     weather == "Haze")
                displayWeather = "Foggy";

            float temp = doc["main"]["temp"];

            String location = doc["name"];

            if (location == "City of Meycauayan") {
                location = "Meycauayan";
            }

            // Fill WeatherData
            data.location = location;
            data.temperature = temp;
            data.condition = displayWeather;

            // Serial Monitor
            Serial.println();
            Serial.println("========== WEATHER ==========");
            Serial.printf("Location    : %s\n", data.location.c_str());
            Serial.printf("Temperature : %.1f °C\n", data.temperature);
            Serial.printf("Condition   : %s\n", data.condition.c_str());
            Serial.println("=============================");
        }
        else {

            Serial.println("JSON Parse Failed");
            data.condition = "Parse Error";
        }

    } else {

        Serial.printf("HTTP Error: %d\n", httpCode);
        data.condition = "HTTP Error";
    }

    http.end();

    return data;
}