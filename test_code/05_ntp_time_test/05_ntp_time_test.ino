
// 05_ntp_time_test

#include <WiFi.h>
#include <time.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  // Sri Lanka time: UTC +5:30
  configTime(19800, 0, "pool.ntp.org");

  Serial.println("Synchronizing time...");

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo, 15000)) {
    Serial.println("Failed to obtain time!");
    return;
  }

  Serial.println("Time synchronized!");
}

void loop() {

  struct tm timeinfo;

  if (getLocalTime(&timeinfo)) {

    Serial.printf(
      "%04d-%02d-%02d %02d:%02d:%02d\n",
      timeinfo.tm_year + 1900,
      timeinfo.tm_mon + 1,
      timeinfo.tm_mday,
      timeinfo.tm_hour,
      timeinfo.tm_min,
      timeinfo.tm_sec
    );
  }
  else {
    Serial.println("Time unavailable!");
  }

  delay(1000);
}
