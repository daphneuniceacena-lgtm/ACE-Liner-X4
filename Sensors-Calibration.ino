const int S1 = 2, S2 = 6, S3 = 7, S4 = 8;

void setup() {
  Serial.begin(9600);
  pinMode(S1, INPUT); pinMode(S2, INPUT);
  pinMode(S3, INPUT); pinMode(S4, INPUT);
}

void loop() {
  Serial.print(digitalRead(S1)); Serial.print("  ");
  Serial.print(digitalRead(S2)); Serial.print("  ");
  Serial.print(digitalRead(S3)); Serial.print("  ");
  Serial.println(digitalRead(S4));
  delay(100);
}