/*
 * ============================================================
 *  Sun Tracking Solar Panel System
 *  Andhra Loyola Institute of Engineering & Technology
 *  Team: 23HP1A0505, 23HP1A0510, 23HP1A0515, 23HP1A0520, 23HP1A0525
 *  Guide: K. Satish Sir
 * ============================================================
 *
 *  COMPONENTS USED (exactly as in PPT):
 *  - Arduino Uno
 *  - 1 x Servo Motor (SG90)
 *  - 2 x LDR (Light Dependent Resistors)
 *  - 2 x 10kΩ Resistors (voltage dividers with LDRs)
 *  - Jumper wires
 *  - Solar panel (mounted on servo horn)
 *
 *  WIRING:
 *  ┌─────────────────────────────────────────┐
 *  │  LEFT LDR  → one end to 5V             │
 *  │             → other end to A0           │
 *  │             → 10kΩ resistor A0 to GND  │
 *  │                                         │
 *  │  RIGHT LDR → one end to 5V             │
 *  │             → other end to A1           │
 *  │             → 10kΩ resistor A1 to GND  │
 *  │                                         │
 *  │  SERVO     → Signal wire to Pin 9       │
 *  │             → Red (VCC) to 5V           │
 *  │             → Brown (GND) to GND        │
 *  └─────────────────────────────────────────┘
 *
 *  HOW TO UPLOAD:
 *  1. Open Arduino IDE
 *  2. Paste this code
 *  3. Tools → Board → Arduino Uno
 *  4. Tools → Port → select your COM port
 *  5. Click Upload (→ arrow button)
 * ============================================================
 */

#include <Servo.h>

// ── Pin Definitions ─────────────────────────────────────────
const int LDR_LEFT  = A0;   // Left  LDR analog input
const int LDR_RIGHT = A1;   // Right LDR analog input
const int SERVO_PIN = 9;    // Servo signal pin

// ── Servo Limits ─────────────────────────────────────────────
const int SERVO_MIN = 10;   // Leftmost  position (degrees)
const int SERVO_MAX = 170;  // Rightmost position (degrees)
const int SERVO_START = 90; // Starting position  (centre)

// ── Sensitivity ──────────────────────────────────────────────
// Difference between LDRs must exceed this to move servo.
// Increase if servo jitters; decrease if tracking feels slow.
const int TOLERANCE = 30;   // LDR units (0–1023 scale)

// ── Servo object ─────────────────────────────────────────────
Servo myServo;
int servoPos = SERVO_START;

// ============================================================
void setup() {
  myServo.attach(SERVO_PIN);
  myServo.write(servoPos);   // Start at centre
  Serial.begin(9600);
  Serial.println("=== Sun Tracking Solar Panel ===");
  Serial.println("Initialised. Tracking started...");
  delay(1000);
}

// ============================================================
void loop() {
  // ── Read LDR values ────────────────────────────────────────
  int leftVal  = analogRead(LDR_LEFT);   // 0 = dark, 1023 = bright
  int rightVal = analogRead(LDR_RIGHT);

  int difference = leftVal - rightVal;

  // ── Serial Monitor Output (open at 9600 baud) ──────────────
  Serial.print("LEFT: ");  Serial.print(leftVal);
  Serial.print("  |  RIGHT: "); Serial.print(rightVal);
  Serial.print("  |  DIFF: ");  Serial.print(difference);
  Serial.print("  |  SERVO: "); Serial.print(servoPos);
  Serial.println("°");

  // ── Tracking Logic ─────────────────────────────────────────
  if (difference > TOLERANCE) {
    // Left side is brighter → move panel LEFT (decrease angle)
    servoPos--;

  } else if (difference < -TOLERANCE) {
    // Right side is brighter → move panel RIGHT (increase angle)
    servoPos++;
  }
  // else: both LDRs read similar → panel is facing the sun, hold position

  // ── Keep servo within safe limits ──────────────────────────
  servoPos = constrain(servoPos, SERVO_MIN, SERVO_MAX);

  // ── Move servo to updated position ─────────────────────────
  myServo.write(servoPos);

  delay(100);   // Wait 100ms before next reading
}
