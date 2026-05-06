void setup() {
  Serial.begin(115200);
   Serial2.begin(115200);
}

void loop() {
  if (Serial2.available()) {
    char a = Serial2.read();
    Serial.println(a);
  }
}
