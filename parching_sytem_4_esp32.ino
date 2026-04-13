#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27

// RFID
#define SS_PIN 5
#define RST_PIN 4
MFRC522 rfid(SS_PIN, RST_PIN);

// Servo
Servo gateServo;
#define SERVO_PIN 13

// Ultrasonic Sensors
#define TRIG_ENTRY 14
#define ECHO_ENTRY 27
#define TRIG_EXIT 26
#define ECHO_EXIT 25

// Buzzer & Red LED
#define BUZZER_PIN 33
#define RED_LED_PIN  32
#define GREEN_LED_PIN 12

// Authorized UIDs
String validUIDs[] = {
  "6D BE 6A 21",
  "53 23 2D AD",
  "A3 6D 90 1D",
  "92 93 0B 21",
  "C2 E9 11 20"
};

void setup() {
  Serial.begin(9600);
  SPI.begin();  // SCK:18, MISO:19, MOSI:23
  rfid.PCD_Init();
  gateServo.attach(SERVO_PIN);

  pinMode(TRIG_ENTRY, OUTPUT);
  pinMode(ECHO_ENTRY, INPUT);
  pinMode(TRIG_EXIT, OUTPUT);
  pinMode(ECHO_EXIT, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  digitalWrite(GREEN_LED_PIN,HIGH);//READY SYSTEM
  gateServo.write(90); // Close gate

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Car Parking Sys");
  lcd.setCursor(0, 1);
  lcd.print("Ready");

  Serial.println("Car Parking System Ready");
}

void loop() {
  if (!isCarAtEntry()) return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Car Detected");
  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");
  Serial.println("Car detected at entry. Please scan card...");

  while (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial());

  String uidStr = getUID();
  Serial.print("Card UID: ");
  Serial.println(uidStr);

  if (isAuthorized(uidStr)) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
    lcd.setCursor(0, 1);
    lcd.print("Opening Gate");
    Serial.println("Authorized card. Opening gate...");
    openGateSlowly();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Car Exiting...");
    Serial.println("Waiting for car to reach exit...");

    while (true) {
      int exitDistance = getDistance(TRIG_EXIT, ECHO_EXIT);
      Serial.print("Exit distance: ");
      Serial.println(exitDistance);
      if (exitDistance > 0 && exitDistance < 6) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Closing Gate...");
        Serial.println("Car detected at exit. Closing gate...");
        closeGateSlowly();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Gate Closed");
        delay(2000);
        lcd.setCursor(0, 0);
        lcd.print("Car Parking ");
        lcd.setCursor(0, 1);
        lcd.print("System Ready");
        break;
      }
      delay(300);
    }
  } else {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, LOW); delay(100);
    digitalWrite(BUZZER_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RED_LED_PIN, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied!");
    lcd.setCursor(0, 1);
    lcd.print("Try Again");
    Serial.println("Access Denied!");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(1000);
}

// -------- Functions --------
String getUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();
  return uid;
}

bool isAuthorized(String uid) {
  for (int i = 0; i < sizeof(validUIDs) / sizeof(validUIDs[0]); i++) {
    if (validUIDs[i] == uid) return true;
  }
  return false;
}

void openGateSlowly() {
  for (int pos = 90; pos >= 0; pos--) {
    gateServo.write(pos);
    delay(15);
  }
}

void closeGateSlowly() {
  for (int pos = 0; pos <= 90; pos++) {
    gateServo.write(pos);
    delay(15);
  }
}

bool isCarAtEntry() {
  int distance = getDistance(TRIG_ENTRY, ECHO_ENTRY);
  Serial.print("Entry distance: ");
  Serial.println(distance);
  return (distance > 0 && distance < 7);
}

int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 20000);
  int distance = duration * 0.034 / 2;
  return distance;
}
