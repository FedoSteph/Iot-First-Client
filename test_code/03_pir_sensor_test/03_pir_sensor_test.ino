
// 03_pir_sensor_test

#define PIR_PIN 4

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);

  Serial.println("PIR Sensor Test Started");
  Serial.println("Waiting for motion...");
}

void loop() {

  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {
    Serial.println("Motion Detected!");
  }
  else {
    Serial.println("No Motion");
  }

  delay(1000);
}
