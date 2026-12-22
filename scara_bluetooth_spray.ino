#include <SoftwareSerial.h>

// Bluetooth pins (RX, TX)
// Connect HC-05 TX -> Arduino D10
// Connect HC-05 RX -> Arduino D11
SoftwareSerial BT(10, 11);

// CNC Shield Enable pin (Active LOW)
#define EN 8

// MOTOR 1 (Base / X-Axis)
#define X_STEP 2
#define X_DIR 5

// MOTOR 2 (Arm / Y-Axis)
#define Y_STEP 3
#define Y_DIR 6

// SPRAY RELAY PIN
#define RELAY_PIN 12

// Change these two if your relay turns ON with HIGH instead of LOW
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

int stepDelay = 1000;      // Speed (lower = faster)
int stepChunk = 20;        // Steps per loop while holding a Bluetooth button
bool sprayState = false;   // Tracks relay ON/OFF state
char cmd = 'S';            // Current Bluetooth command

void setup() {
  Serial.begin(9600);
  BT.begin(9600); // Default baud rate for HC-05 / HC-06

  pinMode(EN, OUTPUT);
  digitalWrite(EN, LOW); // Enable stepper drivers

  pinMode(X_STEP, OUTPUT);
  pinMode(X_DIR, OUTPUT);

  pinMode(Y_STEP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF); // Make sure spray starts OFF

  Serial.println("SCARA Spray Arm Ready!");
}

void loop() {
  // Check if a new command arrived from Bluetooth
  if (BT.available() > 0) {
    char incoming = BT.read();

    // Instant toggle for Spray Relay button
    if (incoming == 'P' || incoming == 'p') {
      sprayState = !sprayState;
      digitalWrite(RELAY_PIN, sprayState ? RELAY_ON : RELAY_OFF);
      Serial.println(sprayState ? "Spray ON" : "Spray OFF");
    }
    // Dedicated Spray ON / OFF commands (optional)
    else if (incoming == 'O') {
      sprayState = true;
      digitalWrite(RELAY_PIN, RELAY_ON);
      Serial.println("Spray ON");
    }
    else if (incoming == 'X') {
      sprayState = false;
      digitalWrite(RELAY_PIN, RELAY_OFF);
      Serial.println("Spray OFF");
    }
    // Auto Painting Cycle (your original movement sequence)
    else if (incoming == 'A' || incoming == 'a') {
      runAutoCycle();
      cmd = 'S'; // Return to stop after cycle
    }
    // Motor movement commands
    else if (incoming == 'L' || incoming == 'R' || incoming == 'U' || incoming == 'D' || incoming == 'S') {
      cmd = incoming;
    }
  }

  // Execute continuous motion while a direction button is held
  switch (cmd) {
    case 'L': // Motor 1 Forward
      digitalWrite(X_DIR, HIGH);
      rotateMotor(X_STEP, stepChunk);
      break;

    case 'R': // Motor 1 Backward
      digitalWrite(X_DIR, LOW);
      rotateMotor(X_STEP, stepChunk);
      break;

    case 'U': // Motor 2 Forward
      digitalWrite(Y_DIR, HIGH);
      rotateMotor(Y_STEP, stepChunk);
      break;

    case 'D': // Motor 2 Backward
      digitalWrite(Y_DIR, LOW);
      rotateMotor(Y_STEP, stepChunk);
      break;

    case 'S': // Stop
    default:
      break;
  }
}

// Function for stepping a motor
void rotateMotor(int stepPin, int steps) {
  for (int i = 0; i < steps; i++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(stepDelay);
  }
}

// Optional: Your original automated sequence triggered by Bluetooth 'A'
void runAutoCycle() {
  digitalWrite(RELAY_PIN, RELAY_ON);  // Turn spray ON

  digitalWrite(X_DIR, HIGH);
  rotateMotor(X_STEP, 1000);
  delay(1000);

  digitalWrite(X_DIR, LOW);
  rotateMotor(X_STEP, 1000);
  delay(1000);

  digitalWrite(Y_DIR, HIGH);
  rotateMotor(Y_STEP, 1650);
  delay(1000);

  digitalWrite(Y_DIR, LOW);
  rotateMotor(Y_STEP, 1650);
  delay(1000);

  digitalWrite(RELAY_PIN, RELAY_OFF); // Turn spray OFF
  sprayState = false;
}
