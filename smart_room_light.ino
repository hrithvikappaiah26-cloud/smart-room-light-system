const int PIR_PIN = 2;
const int LDR_PIN = A0;
const int ROOM_LED = 13;    // room light
const int BUZZER_PIN = 10;  // security alert

// settings you can adjust
const int DARK_THRESHOLD = 300;           // below this = dark
const bool ALERT_ONLY_WHEN_DARK = true;   // false = alert on any motion

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(ROOM_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int light = analogRead(LDR_PIN);
  bool motion = digitalRead(PIR_PIN) == HIGH;
  bool dark = light < DARK_THRESHOLD;

  bool lightOn = dark && motion;
  bool alert = motion && (dark || !ALERT_ONLY_WHEN_DARK);

  digitalWrite(ROOM_LED, lightOn);
  if (alert) tone(BUZZER_PIN, 1000, 200);

  Serial.print("Light: ");
  Serial.print(light);
  Serial.print(dark ? " (dark)" : " (bright)");
  Serial.print(" | Motion: ");
  Serial.print(motion ? "YES" : "NO");
  Serial.print(" | Room light: ");
  Serial.print(lightOn ? "ON" : "OFF");
  Serial.print(" | Alert: ");
  Serial.println(alert ? "ON" : "OFF");

  delay(500);
}
