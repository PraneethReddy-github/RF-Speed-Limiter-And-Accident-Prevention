#include <VirtualWire.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Hardware Pin Assignments
const int receivePin = 11;  // RF Receiver DATA pin
const int ledPin = 13;      // Status LED indicator pin
const int trigPin = 8;      // HC-SR04 Ultrasonic Trigger pin
const int echoPin = 9;      // HC-SR04 Ultrasonic Echo pin

// L298N Motor Driver Pins
const int in1 = 2;          // Left Motor Direction 1
const int in2 = 4;          // Left Motor Direction 2
const int enA = 3;          // Left Motor Speed PWM (Channel A)
const int in3 = 5;          // Right Motor Direction 3
const int in4 = 7;          // Right Motor Direction 4
const int enB = 6;          // Right Motor Speed PWM (Channel B)

// Speed & Timing Constants
unsigned long lastReceiveTime = 0;
const unsigned long maxSpeedDelay = 1000; // 1-second timeout for zone exit
const int maxSpeed = 255;                  // Default max cruising speed
int currentSpeed = maxSpeed;

// I2C 16x2 LCD Display Setup (Address 0x27)
const int lcdAddress = 0x27;
const int lcdColumns = 16;
const int lcdRows = 2;
LiquidCrystal_I2C lcd(lcdAddress, lcdColumns, lcdRows);

int lastDisplayedState = -1; // State tracking to eliminate LCD flicker

void setup() {
  Serial.begin(9600);

  // Configure Motor & Sensor Pin Modes
  pinMode(ledPin, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize VirtualWire RF Receiver at 2000 bps
  vw_setup(2000);
  vw_set_rx_pin(receivePin);
  vw_rx_start();

  // Initialize I2C LCD Display
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Vehicle Ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  // 1. Ultrasonic Distance Measurement
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  // 2. Obstacle Collision Prevention (Threshold: < 20 cm)
  if (distance > 0 && distance < 20) {
    stopspeed();
    if (lastDisplayedState != 1) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Vehicle stopped,");
      lcd.setCursor(0, 1);
      lcd.print("Detected obstacle");
      lastDisplayedState = 1;
    }
    delay(100);
    return;
  }

  // 3. Process Incoming RF Speed Limit Packet
  uint8_t buffer[VW_MAX_MESSAGE_LEN];
  uint8_t buflen = VW_MAX_MESSAGE_LEN;

  if (vw_get_message(buffer, &buflen)) {
    lastReceiveTime = millis();
    digitalWrite(ledPin, HIGH);

    currentSpeed = buffer[0];
    sendspeed(currentSpeed);

    if (lastDisplayedState != 2) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Speed: ");
      lcd.print(currentSpeed);
      lcd.setCursor(0, 1);
      lcd.print("Zone Regulated");
      lastDisplayedState = 2;
    }

    digitalWrite(ledPin, LOW);
  } else if (millis() - lastReceiveTime > maxSpeedDelay) {
    // 4. Out of Zone Timeout (Restores default max speed)
    currentSpeed = maxSpeed;
    sendspeed(currentSpeed);

    if (lastDisplayedState != 3) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Out of zone");
      lcd.setCursor(0, 1);
      lcd.print("Speed: 255");
      lastDisplayedState = 3;
    }
  }

  delay(50); // Short cycle delay for stability
}

// Function to Drive Vehicle Motors at Specified PWM Speed
void sendspeed(int speed) {
  analogWrite(enA, speed);
  analogWrite(enB, speed);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

// Function to Perform Emergency Stop
void stopspeed() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}
