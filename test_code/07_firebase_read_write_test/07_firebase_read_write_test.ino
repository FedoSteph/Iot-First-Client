
// 07_firebase_read_write_test

#include <WiFi.h>
#include <Firebase_ESP_Client.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define DATABASE_URL "https://YOUR_PROJECT_ID-default-rtdb.firebaseio.com"
#define DATABASE_SECRET "YOUR_FIREBASE_DATABASE_SECRET"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Waiting for Firebase...");
}

void loop() {

  if (!Firebase.ready()) {
    Serial.println("Firebase not ready!");
    delay(2000);
    return;
  }

  // WRITE DATA
  float testTemperature = 28.5;

  if (Firebase.RTDB.setFloat(
        &fbdo,
        "/home/test/temperature",
        testTemperature)) {

    Serial.println("Firebase WRITE successful!");
  }
  else {
    Serial.println("Write failed: " + fbdo.errorReason());
  }

  delay(1000);

  // READ DATA
  if (Firebase.RTDB.getFloat(
        &fbdo,
        "/home/test/temperature")) {

    Serial.print("Firebase READ value: ");
    Serial.println(fbdo.floatData());
  }
  else {
    Serial.println("Read failed: " + fbdo.errorReason());
  }

  delay(5000);
}
