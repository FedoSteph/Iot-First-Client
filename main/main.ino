#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <DHT.h>
#include <time.h>

// wifi
#define WIFI_SSID     "404"
#define WIFI_PASSWORD "11111111"

// firebase
#define API_KEY       "AIzaSyBzI9l1vOoIpTzsYSbjZFPBwonYhBmg7Co"
#define DATABASE_URL  "https://transitguard-aa784-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define USER_EMAIL    "vinudana@gmail.com"
#define USER_PASSWORD "123456"

// sensor pins
#define DHT_PIN         2
#define DOOR_PIN        3
#define OUTSIDE_PIR_PIN 4
#define INSIDE_PIR_PIN  5

#define DHT_TYPE DHT11

// database paths
#define TEMP_PATH           "/home/environment/livingRoom/temperature"
#define HUM_PATH            "/home/environment/livingRoom/humidity"
#define DOOR_PATH           "/home/security/doorOpen"
#define OUTSIDE_MOTION_PATH "/home/security/outsideMotion"
#define INSIDE_MOTION_PATH  "/home/security/insideMotion"
#define ENTERED_PATH        "/home/security/entered"
#define LOGS_PATH           "/home/logs"

DHT dht(DHT_PIN, DHT_TYPE);

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// timers
unsigned long lastSecMillis = 0;
unsigned long lastEnvMillis = 0;
const unsigned long SEC_INTERVAL = 1000;
const unsigned long ENV_INTERVAL = 5000;
const int TEMP_THRESHOLD = 31;

// previous states
int lastDoorState = -1;
int lastOutsideState = -1;
int lastInsideState = -1;
bool highTempLogged = false;

// get current time
String getTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return String(millis() / 1000) + "s";
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buf);
}

// save log to firebase
void pushLog(String message, String type) {
  FirebaseJson json;
  json.set("message", message);
  json.set("type", type);
  json.set("timestamp", getTimestamp());

  if (!Firebase.RTDB.pushJSON(&fbdo, LOGS_PATH, &json)) {
    Serial.print("Failed to push log: ");
    Serial.println(fbdo.errorReason());
  }
}

void setup() {
  pinMode(DOOR_PIN, INPUT_PULLUP);
  pinMode(OUTSIDE_PIR_PIN, INPUT);
  pinMode(INSIDE_PIR_PIN, INPUT);
  dht.begin();

  Serial.begin(115200);

  // connect wifi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.print("\nConnected with IP: ");
  Serial.println(WiFi.localIP());



  // start firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;
  config.token_status_callback = tokenStatusCallback;
  config.timeout.serverResponse = 10 * 1000;

  Firebase.reconnectNetwork(true);
  fbdo.setResponseSize(2048);
  Firebase.begin(&config, &auth);
}

void loop() {
  if (!Firebase.ready()) {
    return;
  }

  unsigned long now = millis();

  // check security every 1s
  if (now - lastSecMillis > SEC_INTERVAL || lastSecMillis == 0) {
    lastSecMillis = now;

    bool doorOpen = (digitalRead(DOOR_PIN) == HIGH);
    bool outsideMotion = (digitalRead(OUTSIDE_PIR_PIN) == HIGH);
    bool insideMotion = (digitalRead(INSIDE_PIR_PIN) == HIGH);

    // door sensor
    if ((int)doorOpen != lastDoorState) {
      lastDoorState = doorOpen;
      Firebase.RTDB.setBool(&fbdo, DOOR_PATH, doorOpen);
      Serial.println(doorOpen ? "Door: OPEN" : "Door: CLOSED");
    }

    // outside pir
    if ((int)outsideMotion != lastOutsideState) {
      lastOutsideState = outsideMotion;
      Firebase.RTDB.setBool(&fbdo, OUTSIDE_MOTION_PATH, outsideMotion);
      Serial.println(outsideMotion ? "Outside Motion: DETECTED" : "Outside Motion: CLEAR");

      if (outsideMotion) {
        pushLog("Outside movement detected in premises", "outside");
      }
    }

    // room occupancy (inside pir)
    if ((int)insideMotion != lastInsideState) {
      lastInsideState = insideMotion;
      Firebase.RTDB.setBool(&fbdo, INSIDE_MOTION_PATH, insideMotion);
      Serial.println(insideMotion ? "Room: OCCUPIED" : "Room: EMPTY");
    }

    // house entry alert
    if (doorOpen || insideMotion) {
      if (Firebase.RTDB.getBool(&fbdo, ENTERED_PATH)) {
        bool alreadyEntered = fbdo.boolData();
        if (!alreadyEntered) {
          String reason = doorOpen ? "Door" : "Inside Motion";
          Firebase.RTDB.setBool(&fbdo, ENTERED_PATH, true);
          pushLog("Someone entered the house (" + reason + ")", "security");
          Serial.println("ALERT: Someone entered the house!");
        }
      } else {
        Serial.print("Failed to read entered state: ");
        Serial.println(fbdo.errorReason());
      }
    }
  }

  // check temp and humidity every 5s
  if (now - lastEnvMillis > ENV_INTERVAL || lastEnvMillis == 0) {
    lastEnvMillis = now;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Failed to read DHT11 sensor");
      return;
    }

    Firebase.RTDB.setFloat(&fbdo, TEMP_PATH, temperature);
    Firebase.RTDB.setFloat(&fbdo, HUM_PATH, humidity);
    Serial.println("Temp: " + String(temperature, 1) + " C | Humidity: " + String(humidity, 0) + "%");

    // high temp log
    if (temperature >= TEMP_THRESHOLD && !highTempLogged) {
      pushLog("High temperature detected: " + String(temperature, 1) + " C", "temp");
      highTempLogged = true;
    } else if (temperature < TEMP_THRESHOLD) {
      highTempLogged = false;
    }
  }
}
