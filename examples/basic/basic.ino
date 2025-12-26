#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <SmartTime.h>

// -------- WiFi credentials --------
const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASSWORD";

// -------- Create SmartTime instance --------
// India: UTC +5:30 = 19800 seconds
SmartTime smartTime(19800, 0);

unsigned long lastPrint = 0;

void setup() {
    Serial.begin(115200);
    Serial.println();

    // Connect to WiFi
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(100);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");

    // Start NTP sync (non-blocking)
    smartTime.sync();
}

void loop() {
    // Print formatted time once per second (non-blocking)
    if (millis() - lastPrint >= 1000) {
        lastPrint = millis();

        time_t now = smartTime.now();

        // Wait until NTP has synced
        if (now > 1577836800) { // Jan 1, 2020
            Serial.println(
                smartTime.getFormattedTime("dd-MM-yyyy hh:mm:ss")
            );
        } else {
            Serial.println("Waiting for NTP sync...");
        }
    }
}
