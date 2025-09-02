#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
#define TRIG 9
#define ECHO 10
#define GREEN_LED 7   // LED for PRESENT
#define RED_LED 6     // LED for EMPTY

long duration;
int distance;
bool markedPresent = false;
unsigned long seatTimer = 0;
const unsigned long sitThreshold = 5000; // 5 seconds
const int seatDistance = 30; // cm, adjust

int totalPresent = 0;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH); // seat initially empty

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Attendance Sys");
  lcd.setCursor(0, 1);
  lcd.print("Seat Monitoring");
  delay(2000);
  lcd.clear();

  Serial.begin(9600);
  Serial.println("Seat,Status,Total"); // CSV header
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.034 / 2;

  if (distance < seatDistance && distance > 0) {
    // Student detected
    digitalWrite(RED_LED, LOW); // seat not empty

    if (!markedPresent) {
      if (seatTimer == 0) seatTimer = millis(); // start timer

      lcd.setCursor(0, 0);
      lcd.print("Student Detected");
      lcd.setCursor(0, 1);
      lcd.print("Wait 5s...       ");

      if (millis() - seatTimer >= sitThreshold) {
        markedPresent = true;
        totalPresent++;
        digitalWrite(GREEN_LED, HIGH); // turn on green LED
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Seat 1: PRESENT");
        lcd.setCursor(0, 1);
        lcd.print("Total: ");
        lcd.print(totalPresent);

        // 📌 Send CSV line when student marked present
        Serial.print("1,PRESENT,");
        Serial.println(totalPresent);
      }
    }
  } else {
    // Seat empty
    seatTimer = 0;
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    markedPresent = false;

    lcd.setCursor(0, 0);
    lcd.print("Seat 1: EMPTY  ");
    lcd.setCursor(0, 1);
    lcd.print("Total: ");
    lcd.print(totalPresent);

    // Optional: log empty state
    // Serial.print("1,EMPTY,");
    // Serial.println(totalPresent);
  }

  // Optional: reset attendance via Serial 'r'
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'r' || c == 'R') {
      totalPresent = 0;
      markedPresent = false;
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, HIGH);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Attendance Reset");
      delay(2000);
      lcd.clear();

      Serial.println("RESET,0,0");
    }
  }

  delay(200);
}
