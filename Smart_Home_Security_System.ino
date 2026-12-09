#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);      // Initialize 16x2 LCD with I2C address 0x27

// Pin declarations
const int pirPin = 2;         // PIR sensor
const int trigPin = 3;       // HC-SR04 Trig
const int echoPin = 4;    // HC-SR04 Echo
const int alertPin = 8;    // Shared pin for buzzer and LED

// 3 Gas sensors connected to 3 analog pins
const int gasPin1 = A0;        
const int gasPin2 = A1;        
const int gasPin3 = A2;        
const int gasThreshold = 400;     // Warning threshold

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(alertPin, OUTPUT);
  
  pinMode(gasPin1, INPUT);
  pinMode(gasPin2, INPUT);
  pinMode(gasPin3, INPUT);

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Home Sec.");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  // 1. Read values from 3 gas sensors
  int gasVal1 = analogRead(gasPin1);
  int gasVal2 = analogRead(gasPin2);
  int gasVal3 = analogRead(gasPin3);

  // --- VISUAL DISPLAY ON SERIAL MONITOR ---
  Serial.print("--- [GIAM SAT] --- | ");
  Serial.print("Gas1: "); Serial.print(gasVal1);
  Serial.print(" | Gas2: "); Serial.print(gasVal2);
  Serial.print(" | Gas3: "); Serial.print(gasVal3);
  
  if (gasVal1 > gasThreshold || gasVal2 > gasThreshold || gasVal3 > gasThreshold) {
    Serial.println(" ==> [CANH BAO: CO GAS RÒ RỈ!]");
  } else {
    Serial.println(" ==> [Trang thai Gas: An Toan]");
  }
  // ----------------------------------------------

// GAS SENSOR LOGIC 3: The alarm is triggered if any 1, 2, or all 3 sensors exceed the threshold.  
  bool gasDanger = (gasVal1 > gasThreshold || gasVal2 > gasThreshold || gasVal3 > gasThreshold);

// 2. Handling a gas warning
  if (gasDanger) {
// Use tone(pin, frequency) to make the speaker emit a sound at a frequency of 1000Hz, while simultaneously turning on the LED
    tone(alertPin, 1000); 

    lcd.setCursor(0, 0);
    lcd.print("CANH BAO GAS!   "); 
    lcd.setCursor(0, 1);
    lcd.print("RO RI NGUY HIEM "); 
    delay(500); 
  } 
  else {
// Turn off sound and lights when there is no gas hazard
    noTone(alertPin);

// 3. If no gas is present, proceed with the standard logic for the PIR and ultrasonic sensors
    int pirState = digitalRead(pirPin);
    long distanceCm = getDistance(); 
    float distanceM = distanceCm / 100.0;

    if (pirState == HIGH) {
      tone(alertPin, 2000); // Emit a beep at a different frequency when someone is present
      delay(100);
      noTone(alertPin);

      lcd.setCursor(0, 0);
      lcd.print("NHA CO NGUOI VAO"); 
      lcd.setCursor(0, 1);
      lcd.print("KC:");
      lcd.print(distanceM, 2);
      lcd.print("m           ");
      delay(1500); 
    } 
    else {
      noTone(alertPin);

      lcd.setCursor(0, 0);
lcd.print("Status: Normal  ");
      lcd.setCursor(0, 1);
      lcd.print("Dist: ");
      lcd.print(distanceM, 2);
      lcd.print("m   ");
      delay(500); 
    }
  }
}

// Function for measuring distance using the HC-SR04
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2; 
  return distance;
} 
