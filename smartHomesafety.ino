#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define MQ2_PIN A0
#define MQ4_PIN A1
#define LDR_PIN A2
#define BUZZER 5
#define RELAY_LIGHT 6
#define LED_PIN 7

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int MQ2_THRESHOLD = 80;
const int MQ4_THRESHOLD = 450;
const int LDR_THRESHOLD = 150;
const float TEMP_THRESHOLD = 35.0;

void setup() {
  pinMode(MQ2_PIN, INPUT);
  pinMode(MQ4_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY_LIGHT, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER, HIGH);
  digitalWrite(RELAY_LIGHT, HIGH);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Home Safety");
  lcd.setCursor(0, 1);
  lcd.print("System Booting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT Failed! Retrying...");
    delay(500);
    return;
  }

  int mq2Value = analogRead(MQ2_PIN);
  int mq4Value = analogRead(MQ4_PIN);
  int ldrValue = analogRead(LDR_PIN);

  bool smokeDetected = (mq2Value > MQ2_THRESHOLD);
  bool methaneDetected = (mq4Value > MQ4_THRESHOLD);
  bool gasDetected = smokeDetected || methaneDetected;
  bool tempAlert = (temperature > TEMP_THRESHOLD);
  bool darkDetected = (ldrValue < LDR_THRESHOLD);

  // --- LIGHT CONTROL (LCD always ON now) ---
  if (darkDetected) {
    digitalWrite(RELAY_LIGHT, LOW);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(RELAY_LIGHT, HIGH);
    digitalWrite(LED_PIN, LOW);
  }
  lcd.backlight();

  // --- BUZZER CONTROL ---
  if (gasDetected || tempAlert) {
    digitalWrite(BUZZER, LOW);
  } else {
    digitalWrite(BUZZER, HIGH);
  }

  // --- LCD DISPLAY ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);
  if (smokeDetected) lcd.print("SMOKE ALERT!");
  else if (methaneDetected) lcd.print("METHANE LEAK!");
  else if (tempAlert) lcd.print("HIGH TEMP!");
  else if (darkDetected) lcd.print("Dark-Light ON");
  else lcd.print("All Safe :)");

  // --- SERIAL DEBUG ---
  Serial.print("MQ2="); Serial.print(mq2Value);
  Serial.print(" MQ4="); Serial.print(mq4Value);
  Serial.print(" LDR="); Serial.print(ldrValue);
  Serial.print(" T="); Serial.print(temperature);
  Serial.print(" H="); Serial.print(humidity);
  Serial.print(" | Alerts: S="); Serial.print(smokeDetected);
  Serial.print(" M="); Serial.print(methaneDetected);
  Serial.print(" Temp="); Serial.print(tempAlert);
  Serial.print(" Dark="); Serial.println(darkDetected);

  delay(1500);
}
