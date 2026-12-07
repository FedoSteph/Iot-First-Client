#define PIR_PIN 4

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  Serial.println("PIR Motion Sensor Test Started...");
}

void loop() {
  bool motion = (digitalRead(PIR_PIN) == HIGH);
  Serial.println(motion ? "Motion: DETECTED" : "Motion: CLEAR");
  delay(500);
}
