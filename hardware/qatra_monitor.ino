#include "DHT.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ============================================
//   QATRA v1.1 — Smart Irrigation Monitor
// ============================================

// --- DHT11 ---
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// --- LCD ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Button ---
#define BUTTON_PIN 7

// --- Threshold ---
#define HUMIDITY_THRESHOLD 60.0

// --- State ---
int currentScreen = 0;
float lastHumidity = 0.0;
float lastTemperature = 0.0;
bool sensorError = false;

// --- Debounce ---
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
#define DEBOUNCE_DELAY 200

// --- Timing ---
unsigned long lastReadTime = 0;
#define READ_INTERVAL 2000

// ============================================
//   CUSTOM LCD CHARACTERS (PROGRESS BAR)
// ============================================
byte fullBlock[8] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111
};

byte emptyBlock[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};

// ============================================
//   HUMIDITY BAR FUNCTION
// ============================================
void drawHumidityBar(float humidity)
{
  int bars = map((int)humidity, 0, 100, 0, 10);

  for (int i = 0; i < 10; i++) {
    if (i < bars) lcd.write(byte(0));
    else lcd.write(byte(1));
  }
}

// ============================================
//   DISPLAY FUNCTION
// ============================================
void displayScreen() {
  lcd.clear();

  if (sensorError) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    lcd.setCursor(0, 1);
    lcd.print("Check wiring");
    return;
  }

  // --- Screen 0: Temperature ---
  if (currentScreen == 0) {

    lcd.setCursor(0, 0);
    lcd.print("Temperature");

    lcd.setCursor(0, 1);
    lcd.print(lastTemperature, 1);
    lcd.print(" C");

  }

  // --- Screen 1: HUMIDITY BAR (NEW) ---
  else if (currentScreen == 1) {

    lcd.setCursor(0, 0);
    lcd.print("Humidity ");
    lcd.print((int)lastHumidity);
    lcd.print("%");

    lcd.setCursor(0, 1);
    drawHumidityBar(lastHumidity);
  }

  // --- Screen 2: ACTION ---
  else if (currentScreen == 2) {

    if (lastHumidity < HUMIDITY_THRESHOLD) {
      lcd.setCursor(0, 0);
      lcd.print("!! WATER NOW !!");

      lcd.setCursor(0, 1);
      lcd.print("Plant thirsty");
    } 
    else {
      lcd.setCursor(0, 0);
      lcd.print("Plant is OK");

      lcd.setCursor(0, 1);
      lcd.print("No water needed");
    }
  }
}

// ============================================
//   SETUP
// ============================================
void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.begin();

  lcd.init();
  lcd.backlight();

  // Create custom characters
  lcd.createChar(0, fullBlock);
  lcd.createChar(1, emptyBlock);

  lcd.setCursor(0, 0);
  lcd.print("QATRA v1.1");
  lcd.setCursor(0, 1);
  lcd.print("Initializing");
  delay(2000);
  lcd.clear();

  lastHumidity = dht.readHumidity();
  lastTemperature = dht.readTemperature();

  sensorError = isnan(lastHumidity) || isnan(lastTemperature);

  displayScreen();
}

// ============================================
//   LOOP
// ============================================
void loop() {

  unsigned long now = millis();

  // --- Sensor update ---
  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      sensorError = true;
    } else {
      sensorError = false;
      lastHumidity = h;
      lastTemperature = t;
    }

    displayScreen();

    if (!sensorError) {
      Serial.print(lastHumidity);
      Serial.print(",");
      Serial.println(lastTemperature);
    } else {
      Serial.println("ERROR");
    }
  }

  // --- Button ---
  int reading = digitalRead(BUTTON_PIN);

  if (reading == LOW && lastButtonState == HIGH) {
    if (now - lastDebounceTime >= DEBOUNCE_DELAY) {
      lastDebounceTime = now;
      currentScreen = (currentScreen + 1) % 3;
      displayScreen();
    }
  }

  lastButtonState = reading;
}