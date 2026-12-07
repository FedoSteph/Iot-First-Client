#define DOOR_PIN 3

void setup() {
  Serial.begin(115200);
  pinMode(DOOR_PIN, INPUT_PULLUP);
  Serial.println("Door Sensor Test Started...");
}

void loop() {
  bool doorOpen = (digitalRead(DOOR_PIN) == HIGH);
  Serial.println(doorOpen ? "Door: OPEN" : "Door: CLOSED");
  delay(500);
}
