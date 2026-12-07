
// 08_firebase_log_test

#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <time.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define DATABASE_URL "https://YOUR_PROJECT_ID-default-rtdb.firebaseio.com"
#define DATABASE_SECRET "YOUR_FIREBASE_DATABASE_SECRET"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

String getTimestamp() {

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return String(millis() / 1000) + "s";
  }

  char buf[25];

  strftime(buf, sizeof(buf),
           "%Y-%m-%d %H:%M:%S", &timeinfo);

  return String(buf);
}

void pushLog(String message, String type) {

  FirebaseJson json;

  json.set("message", message);
  json.set("type", type);
  json.set("timestamp", getTimestamp());

  if (Firebase.RTDB.pushJSON(
        &fbdo,
        "/home/logs",
        &json)) {

    Serial.println("Event log saved!");
  }
  else {
    Serial.println("Log failed: " + fbdo.errorReason());
  }
}

void setup() {

  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  configTime(19800, 0, "pool.ntp.org");

  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {

  if (Firebase.ready()) {

    pushLog(
      "Test event from ESP32",
      "test"
    );

    delay(10000);
  }
}
