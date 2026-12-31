#include <Servo.h>

// Create 6 Servo objects for Dots 1 to 6
Servo servos[6];
const int servoPins[6] = {2, 3, 4, 5, 6, 7};

// Adjust these angles to match your physical horn mounting:
// Left column (Dots 1, 2, 3 -> indices 0, 1, 2)
const int LEFT_DOWN  = 0;
const int LEFT_UP    = 90;

// Right column (Dots 4, 5, 6 -> indices 3, 4, 5)
// Mirrored because the right servos face the left servos
const int RIGHT_DOWN = 180;
const int RIGHT_UP   = 90;

// Standard 6-dot Braille patterns: {Dot1, Dot2, Dot3, Dot4, Dot5, Dot6}
// 1 = Raised (UP), 0 = Flat (DOWN)
const byte brailleLetters[26][6] = {
  {1,0,0, 0,0,0}, // A
  {1,1,0, 0,0,0}, // B
  {1,0,0, 1,0,0}, // C
  {1,0,0, 1,1,0}, // D
  {1,0,0, 0,1,0}, // E
  {1,1,0, 1,0,0}, // F
  {1,1,0, 1,1,0}, // G
  {1,1,0, 0,1,0}, // H
  {0,1,0, 1,0,0}, // I
  {0,1,0, 1,1,0}, // J
  {1,0,1, 0,0,0}, // K
  {1,1,1, 0,0,0}, // L
  {1,0,1, 1,0,0}, // M
  {1,0,1, 1,1,0}, // N
  {1,0,1, 0,1,0}, // O
  {1,1,1, 1,0,0}, // P
  {1,1,1, 1,1,0}, // Q
  {1,1,1, 0,1,0}, // R
  {0,1,1, 1,0,0}, // S
  {0,1,1, 1,1,0}, // T
  {1,0,1, 0,0,1}, // U
  {1,1,1, 0,0,1}, // V
  {0,1,0, 1,1,1}, // W
  {1,0,1, 1,0,1}, // X
  {1,0,1, 1,1,1}, // Y
  {1,0,1, 0,1,1}  // Z
};

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 6; i++) {
    servos[i].attach(servoPins[i]);
  }

  resetMatrix();
  Serial.println("=== 3x2 Braille Servo Matrix Ready ===");
  Serial.println("Type a letter (A-Z) or text and press Enter:");
}

void loop() {
  if (Serial.available() > 0) {
    char ch = Serial.read();

    // Ignore newline / carriage return characters
    if (ch == '\n' || ch == '\r') {
      return;
    }

    // Convert lowercase to uppercase
    if (ch >= 'a' && ch <= 'z') {
      ch = ch - 'a' + 'A';
    }

    if (ch >= 'A' && ch <= 'Z') {
      int index = ch - 'A';
      Serial.print("Displaying character: ");
      Serial.println(ch);
      displayPattern(brailleLetters[index]);
      delay(1500); // Hold each letter for 1.5 seconds if typing a word
    } 
    else if (ch == ' ') {
      Serial.println("Space (clearing matrix)");
      resetMatrix();
      delay(1000);
    } 
    else {
      Serial.print("Unsupported character: ");
      Serial.println(ch);
    }
  }
}

void displayPattern(const byte pattern[6]) {
  for (int i = 0; i < 6; i++) {
    int angle;
    if (i < 3) {
      // Left column (Dots 1, 2, 3)
      angle = (pattern[i] == 1) ? LEFT_UP : LEFT_DOWN;
    } else {
      // Right column (Dots 4, 5, 6)
      angle = (pattern[i] == 1) ? RIGHT_UP : RIGHT_DOWN;
    }
    servos[i].write(angle);
    delay(40); // Slight stagger reduces peak current spike
  }

  // Print visual matrix to Serial Monitor
  Serial.print(pattern[0]); Serial.print(" "); Serial.println(pattern[3]);
  Serial.print(pattern[1]); Serial.print(" "); Serial.println(pattern[4]);
  Serial.print(pattern[2]); Serial.print(" "); Serial.println(pattern[5]);
  Serial.println("---");
}

void resetMatrix() {
  const byte empty[6] = {0, 0, 0, 0, 0, 0};
  displayPattern(empty);
}
