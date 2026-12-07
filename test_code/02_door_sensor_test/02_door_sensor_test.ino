
// 02_door_sensor_test

#define DOOR_PIN 25

void setup() {
  Serial.begin(115200);

  pinMode(DOOR_PIN, INPUT_PULLUP);

  Serial.println("Door Sensor Test Started");
}

void loop() {

  bool doorOpen = (digitalRead(DOOR_PIN) == HIGH);

  if (doorOpen) {
    Serial.println("Door OPEN!");
  }
  else {
    Serial.println("Door CLOSED");
  }

  delay(1000);
}
