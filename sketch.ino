#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address 0x27, 20 columns, 4 rows
LiquidCrystal_I2C lcd(0x27, 20, 4);

int gasSensor = A0;
int redLED = 7;
int greenLED = 6;
int buzzer = 8;

int gasThreshold = 400;

void setup() {

  Serial.begin(9600);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  // Display project title
  lcd.setCursor(0, 0);
  lcd.print("IoT-Based Gas");

  lcd.setCursor(0, 1);
  lcd.print("Leakage Detection");

  lcd.setCursor(0, 2);
  lcd.print("and Alert System");

  lcd.setCursor(0, 3);
  lcd.print("Starting System...");

  delay(2000);

  Serial.println("GAS LEAKAGE DETECTION");
  Serial.println("Enter Threshold (0-1023):");
}

void loop() {

  // Enter threshold through Serial Monitor
  if (Serial.available() > 0) {

    int newThreshold = Serial.parseInt();

    if (newThreshold >= 0 && newThreshold <= 1023) {
      gasThreshold = newThreshold;

      Serial.print("New Threshold: ");
      Serial.println(gasThreshold);
    }

    while (Serial.available() > 0) {
      Serial.read();
    }
  }

  // Read gas sensor
  int gasValue = analogRead(gasSensor);

  lcd.setCursor(0, 0);
  lcd.print("IoT-Based Gas       ");

  lcd.setCursor(0, 1);
  lcd.print("Leakage Detection   ");

  lcd.setCursor(0, 2);
  lcd.print("and Alert System    ");

  // LCD gas value and threshold
  char lcdLine[21];

  if (gasValue > gasThreshold) {

    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

    // Continuous buzzer sound
    tone(buzzer, 1000);

    snprintf(lcdLine, sizeof(lcdLine),
             "G:%d T:%d LEAK",
             gasValue, gasThreshold);

    Serial.println("GAS LEAKAGE DETECTED!");
    Serial.println("RED LED: ON");
    Serial.println("GREEN LED: OFF");
    Serial.println("BUZZER: ON");

  }

  else {

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);

    noTone(buzzer);
    digitalWrite(buzzer, LOW);

    snprintf(lcdLine, sizeof(lcdLine),
             "G:%d T:%d NORMAL",
             gasValue, gasThreshold);

    Serial.println("GAS LEVEL NORMAL");
    Serial.println("RED LED: OFF");
    Serial.println("GREEN LED: ON");
    Serial.println("BUZZER: OFF");
  }

  lcd.setCursor(0, 3);
  lcd.print("                    ");
  lcd.setCursor(0, 3);
  lcd.print(lcdLine);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  Serial.print("Threshold: ");
  Serial.println(gasThreshold);

  Serial.println("----------------------");

  delay(500);
}

