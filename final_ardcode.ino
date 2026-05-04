#include <SoftwareSerial.h>

// HC-05
SoftwareSerial BT(10, 11);

// Sensors
int levelPin = A0;
int tdsPin   = A1;
int flowPin  = 2;

// Outputs
int relayPin  = 8;
int buzzerPin = 9;

// LEDs (UPDATED AS YOU SAID)
int greenLED  = 4;  // D4
int yellowLED = 3;  // D3
int redLED    = 5;  // D5

// Variables
volatile int flowPulse = 0;
float flowRate;

// Thresholds
int levelThreshold = 300;
int tdsThreshold   = 500;

void countPulse() {
  flowPulse++;
}

void setup() {
  Serial.begin(115200);
  BT.begin(115200);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(flowPin, INPUT);

  attachInterrupt(digitalPinToInterrupt(flowPin), countPulse, RISING);

  digitalWrite(relayPin, LOW);
}

void loop() {

  int levelValue = analogRead(levelPin);
  int tdsValue   = analogRead(tdsPin);

  // Flow calculation
  flowPulse = 0;
  delay(1000);
  flowRate = flowPulse / 7.5;

  // -------- LOGIC --------

  // Water level
  if (levelValue > levelThreshold) {
    digitalWrite(greenLED, HIGH);
  } else {
    digitalWrite(greenLED, LOW);
    digitalWrite(relayPin, LOW);
  }

  // TDS
  if (tdsValue > tdsThreshold) {
    digitalWrite(yellowLED, HIGH);
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(yellowLED, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  // Flow
  if (flowRate < 1.0) {
    digitalWrite(redLED, HIGH);
  } else {
    digitalWrite(redLED, LOW);
  }

  // -------- SEND DATA --------
  BT.print("TDS:");
  BT.print(tdsValue);
  BT.print(",FLOW:");
  BT.print(flowRate);
  BT.print(",LEVEL:");

  if (levelValue > levelThreshold)
    BT.println("HIGH");
  else
    BT.println("LOW");

  // -------- RECEIVE --------
  if (BT.available()) {
    String cmd = BT.readString();

    if (cmd.indexOf("PUMP_ON") != -1 && levelValue > levelThreshold) {
      digitalWrite(relayPin, HIGH);
    }

    if (cmd.indexOf("PUMP_OFF") != -1) {
      digitalWrite(relayPin, LOW);
    }
  }

  delay(1000);
}