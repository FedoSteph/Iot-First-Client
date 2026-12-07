#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <DHT.h>
#include <time.h>

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define DATABASE_URL "https://YOUR_PROJECT_ID-default-rtdb.firebaseio.com"
#define DATABASE_SECRET "YOUR_FIREBASE_DATABASE_SECRET"

#define DHT_PIN 2
#define DOOR_PIN 3
#define PIR_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long lastEnvReadTime = 0;
unsigned long lastSecReadTime = 0;
bool prevDoorOpen = false;
bool prevMotion = false;
bool highTempLogged = false;

String getTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return String(millis() / 1000) + "s";
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buf);
}

void pushLog(String message, String type) {
  FirebaseJson json;
  json.set("message", message);
  json.set("type", type);
  json.set("timestamp", getTimestamp());
  Firebase.RTDB.pushJSON(&fbdo, "/home/logs", &json);
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  configTime(19800, 0, "pool.ntp.org");
}

void connectFirebase() {
  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void readEnvironment() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    return;
  }

  Firebase.RTDB.setFloat(&fbdo, "/home/environment/livingRoom/temperature", temperature);
  Firebase.RTDB.setFloat(&fbdo, "/home/environment/livingRoom/humidity", humidity);

  int threshold = 31;
  if (Firebase.RTDB.getInt(&fbdo, "/home/controls/tempThreshold")) {
    threshold = fbdo.intData();
  }

  if (temperature >= threshold && !highTempLogged) {
    pushLog("High temperature detected: " + String(temperature, 1) + " C", "temp");
    highTempLogged = true;
  } else if (temperature < threshold) {
    highTempLogged = false;
  }
}

void checkSecurity() {
  bool doorOpen = (digitalRead(DOOR_PIN) == HIGH);
  bool motion = (digitalRead(PIR_PIN) == HIGH);

  if (doorOpen != prevDoorOpen) {
    Firebase.RTDB.setBool(&fbdo, "/home/security/doorOpen", doorOpen);
    prevDoorOpen = doorOpen;
  }

  if (motion != prevMotion) {
    Firebase.RTDB.setBool(&fbdo, "/home/security/motionDetected", motion);
    prevMotion = motion;
  }

  bool armed = true;
  if (Firebase.RTDB.getBool(&fbdo, "/home/security/armed")) {
    armed = fbdo.boolData();
  }

  bool alreadyEntered = false;
  if (Firebase.RTDB.getBool(&fbdo, "/home/security/entered")) {
    alreadyEntered = fbdo.boolData();
  }

  if (armed && (doorOpen || motion) && !alreadyEntered) {
    String now = getTimestamp();
    String reason = doorOpen ? "Front Door" : "PIR Motion";
    Firebase.RTDB.setBool(&fbdo, "/home/security/entered", true);
    Firebase.RTDB.setString(&fbdo, "/home/security/lastEntryTime", now);
    pushLog("Someone entered the house (" + reason + ")", "security");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(DOOR_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);
  dht.begin();
  connectWiFi();
  connectFirebase();
}

void loop() {
  if (!Firebase.ready()) {
    return;
  }

  unsigned long now = millis();

  if (now - lastSecReadTime >= 1000) {
    lastSecReadTime = now;
    checkSecurity();
  }

  if (now - lastEnvReadTime >= 5000) {
    lastEnvReadTime = now;
    readEnvironment();
  }
}
