#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==================== PIN DEFINITIONS ====================
const int TRIG_PIN = 5;
const int ECHO_PIN = 6;
const int BUZZER_PIN = 7;
const int LED_RED = 10;
const int LED_GREEN = 11;

// ==================== CONSTANTS ====================
const int DISTANCE_THRESHOLD = 60;  // cm - Alert threshold
const int MEASURE_INTERVAL = 200;     // ms between measurements

// ==================== LCD SETUP ====================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==================== GLOBAL VARIABLES ====================
unsigned long lastMeasureTime = 0;
int currentDistance = -1;
bool alertActive = false;
unsigned long alertTimer = 0;

// Custom characters
byte heart[8] = {
  0b00000, 0b01010, 0b11111, 0b11111,
  0b11111, 0b01110, 0b00100, 0b00000
};

byte warning[8] = {
  0b00100, 0b00100, 0b01110, 0b01110,
  0b01110, 0b11111, 0b11111, 0b00000
};

// ==================== SETUP ====================
void setup() {
  Serial.begin(9600);
  Serial.println(F("=== Auto Distance Monitor ==="));
  Serial.println(F("Green: Safe | Red: Danger < 60cm"));

  lcd.init();
  lcd.backlight();
  lcd.createChar(0, heart);
  lcd.createChar(1, warning);
  
  showBootScreen();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  allLedsOff();
  noTone(BUZZER_PIN);
}

// ==================== MAIN LOOP ====================
void loop() {
  // Auto measurement every MEASURE_INTERVAL ms
  if (millis() - lastMeasureTime > MEASURE_INTERVAL) {
    lastMeasureTime = millis();
    
    // Measure distance
    currentDistance = measureDistance();
    
    // Display result
    showResult(currentDistance);
    
    // Serial output
    Serial.print(F("Distance: "));
    Serial.print(currentDistance);
    Serial.println(F(" cm"));
  }

  // Handle alert buzzer pattern (non-blocking siren)
  if (alertActive) {
    updateAlertBuzzer();
  }

  delay(10);
}

// ==================== MEASUREMENT ====================
long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  
  long distance = duration * 0.0343 / 2;
  if (distance < 2) distance = 2;
  if (distance > 400) distance = 400;
  return distance;
}

// ==================== DISPLAY & ALERTS ====================
void showBootScreen() {
  lcd.setCursor(0, 0);
  lcd.print(" Auto Distance  ");
  lcd.setCursor(0, 1);
  lcd.write(byte(0));
  lcd.print("  Monitor Ready ");
  lcd.write(byte(0));
  delay(1500);
  lcd.clear();
}

void showResult(int distance) {
  if (distance < 0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Error: No echo!");
    lcd.setCursor(0, 1);
    lcd.print("Check sensor");
    allLedsOff();
    digitalWrite(LED_RED, HIGH); // Error = Red LED
    noTone(BUZZER_PIN);
    alertActive = false;
    return;
  }

  // Line 1: Distance
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm  ");
  
  // Add padding for clean display
  if (distance < 10) lcd.print("  ");
  else if (distance < 100) lcd.print(" ");

  // Line 2: Status
  lcd.setCursor(0, 1);

  if (distance < DISTANCE_THRESHOLD) {
    // DANGER ZONE - RED LED + BUZZER
    lcd.write(byte(1));
    lcd.print(" DANGER! ");
    lcd.print(distance);
    lcd.print("cm");

    // Red ON, Green OFF
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);

    // Activate alert buzzer
    alertActive = true;
    alertTimer = millis();

  } else {
    // SAFE ZONE - GREEN LED, NO BUZZER
    lcd.write(byte(0));
    lcd.print(" SAFE    ");
    lcd.print(distance);
    lcd.print("cm");

    // Green ON, Red OFF
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);

    // No alert
    alertActive = false;
    noTone(BUZZER_PIN);
  }
}

// ==================== BUZZER ALERT PATTERN ====================
void updateAlertBuzzer() {
  // Non-blocking siren effect
  unsigned long elapsed = millis() - alertTimer;
  
  if (elapsed % 400 < 200) {
    tone(BUZZER_PIN, 1000);
  } else {
    tone(BUZZER_PIN, 800);
  }
}

// ==================== LED CONTROL ====================
void allLedsOff() {
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);
}