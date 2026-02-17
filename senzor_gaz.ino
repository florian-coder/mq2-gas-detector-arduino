#include <LiquidCrystal.h>

const int MQ2_PIN        = A0;
const int GAS_THRESHOLD  = 300;

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// folosim LED-ul de pe pinul 13
const int LED_PIN = LED_BUILTIN;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  pinMode(LED_PIN, OUTPUT);

  lcd.print("Calibrating...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int raw     = analogRead(MQ2_PIN);
  float voltage = raw * (5.0 / 1023.0);
  bool gasDetected = (raw <= GAS_THRESHOLD);

  // Serial Monitor
  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print("  V: ");
  Serial.print(voltage, 2);
  Serial.print("V  -> ");
  Serial.println(gasDetected ? "GAS!" : "SAFE");

  // LCD
  lcd.setCursor(0, 0);
  lcd.print("Lvl:");
  lcd.print(raw);
  lcd.print("    ");

  lcd.setCursor(0, 1);
  if (gasDetected) {
    lcd.print("** GAS DETECT **");
  } else {
    lcd.print("     SAFE     ");
  }

  // Aprindere/stingere LED_BUILTIN:
  if (gasDetected) {
    // Blink rapid cand este gaz
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  } else {
    // Aprins continuu daca e safe
    digitalWrite(LED_PIN, HIGH);
    delay(500);
  }
}
