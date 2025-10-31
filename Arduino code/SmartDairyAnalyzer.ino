#include <LiquidCrystal.h>

#define SensorPin A0
#define ButtonPin A1  // Push button for changing sample

// LCD 1 - pH Value Display
LiquidCrystal lcd1(12, 11, 5, 4, 3, 2);

// LCD 2 - Suggestion Display
LiquidCrystal lcd2(10, 9, 8, 7, 6, 13);

unsigned long int avgValue;
int buf[10], temp;
float phValue;

int mode = 0; // 0 = Milk, 1 = Paneer, 2 = Curd
bool lastButtonState = HIGH;

// ----------------------- SETUP -------------------------
void setup() {
  Serial.begin(9600);

  pinMode(ButtonPin, INPUT_PULLUP); // Using internal pull-up resistor

  lcd1.begin(16, 2);
  lcd2.begin(16, 2);

  lcd1.setCursor(0, 0);
  lcd1.print("pH Sensor Meter");
  lcd1.setCursor(0, 1);
  lcd1.print("EIF - SOHAIL");
  delay(2000);
  lcd1.clear();

  lcd2.setCursor(0, 0);
  lcd2.print("Smart Dairy Tester");
  delay(2000);
  lcd2.clear();
}

// ----------------------- LOOP -------------------------
void loop() {
  checkButton(); // Check if button pressed to switch product

  // Reading and averaging pH sensor values
  for (int i = 0; i < 10; i++) {
    buf[i] = analogRead(SensorPin);
    delay(10);
  }

  // Sort sensor readings
  for (int i = 0; i < 9; i++) {
    for (int j = i + 1; j < 10; j++) {
      if (buf[i] > buf[j]) {
        temp = buf[i];
        buf[i] = buf[j];
        buf[j] = temp;
      }
    }
  }

  avgValue = 0;
  for (int i = 2; i < 8; i++)
    avgValue += buf[i];

  phValue = (float)avgValue * 5.0 / 1024 / 6;
  phValue = 3.5 * phValue;

  Serial.print("pH: ");
  Serial.println(phValue, 2);

  // Display pH on LCD1
  lcd1.clear();
  lcd1.setCursor(0, 0);
  lcd1.print("pH Value: ");
  lcd1.print(phValue, 2);

  // Display product condition on LCD2 based on mode
  lcd2.clear();

  if (mode == 0) { 
    // ---------- MILK ----------
    lcd2.setCursor(0, 0);
    lcd2.print("Milk Status:");
    if (phValue >= 6.6 && phValue <= 6.9) {
      lcd2.setCursor(0, 1);
      lcd2.print("Fresh - Safe to Use");
    } 
    else if (phValue >= 6.2 && phValue < 6.6) {
      lcd2.setCursor(0, 1);
      lcd2.print("Border - Boil Now");
    } 
    else {
      lcd2.setCursor(0, 1);
      lcd2.print("Spoiled - Discard");
    }
  }

  else if (mode == 1) { 
    // ---------- PANEER ----------
    lcd2.setCursor(0, 0);
    lcd2.print("Paneer Status:");
    if (phValue >= 6.3 && phValue <= 6.5) {
      lcd2.setCursor(0, 1);
      lcd2.print("Fresh - 8Hrs Safe");
    } 
    else if (phValue >= 6.0 && phValue < 6.3) {
      lcd2.setCursor(0, 1);
      lcd2.print("Border - Refrigerate");
    } 
    else {
      lcd2.setCursor(0, 1);
      lcd2.print("Spoiled - Discard");
    }
  }

  else if (mode == 2) { 
    // ---------- CURD ----------
    lcd2.setCursor(0, 0);
    lcd2.print("Curd Status:");
    if (phValue >= 4.4 && phValue <= 4.6) {
      lcd2.setCursor(0, 1);
      lcd2.print("Fresh - Ready Eat");
    } 
    else if (phValue >= 4.0 && phValue < 4.4) {
      lcd2.setCursor(0, 1);
      lcd2.print("Sour - Refrigerate");
    } 
    else {
      lcd2.setCursor(0, 1);
      lcd2.print("Too Sour - Discard");
    }
  }

  delay(1000);
}

// ----------------------- BUTTON HANDLER -------------------------
void checkButton() {
  bool currentState = digitalRead(ButtonPin);
  if (currentState == LOW && lastButtonState == HIGH) {
    delay(200); // Debounce delay
    mode = (mode + 1) % 3;

    lcd2.clear();
    lcd2.setCursor(0, 0);
    lcd2.print("Selected:");
    lcd2.setCursor(0, 1);
    if (mode == 0) lcd2.print("Milk Mode");
    else if (mode == 1) lcd2.print("Paneer Mode");
    else lcd2.print("Curd Mode");

    delay(1000);
  }
  lastButtonState = currentState;
}
