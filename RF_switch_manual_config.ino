// Author: Sheng-Hsun (Bill) Kung
// Based on code written by: Harishvin Sasikumar
// Description:
// Script to send a RESET and SET pulse to the RF switch using the banana plug Fischer cable. Mannual reconfiguration of channel banana plugs required. 

bool shouldRun = true;

// Set variables
int pin_RESET = 22; // Change according to wiring
int pin_SET = 23; // Change according to wiring
int time_RESET = 30; // Pulse width of RESET pulse in ms (30 ms minimum recommended)
int time_SET = 30; // Pulse width of SET pulse in ms (30 ms minimum recommended)
int time_wait = 5000; // Delay time between RESET and SET pulses in ms

void setup() {
  Serial.begin(9600);
}

// Function to set pulse length
void switchRelay() {

  // Set RESET pin as output
  pinMode(pin_RESET, OUTPUT);
  // Turn on (set pin HIGH)
  digitalWrite(pin_RESET, HIGH);
  // Wait
  delay(time_RESET);
  // Turn off (set pin LOW)
  digitalWrite(pin_RESET, LOW);
  // Announce pulse sent
  Serial.print("A RESET pulse has been applied of this length [ms]: ");
  Serial.println(time_RESET);

  // Announce waiting
  Serial.print("Waiting [ms]: ");
  Serial.println(time_wait);
  // Wait 5 seconds
  delay(time_wait);

  // Set SET pin as output
  pinMode(pin_SET, OUTPUT);
  // Turn on (set pin HIGH)
  digitalWrite(pin_SET, HIGH);
  // Wait
  delay(time_SET);
  // Turn off (set pin LOW)
  digitalWrite(pin_SET, LOW);
  // Announce pulse sent
  Serial.print("A SET pulse has been applied of this length [ms]: ");
  Serial.println(time_SET);
}

void loop() {
  if (shouldRun) {
    // Print prompt
    Serial.println("\nIdle. Press ENTER to proceed with switching (RESET -> Wait -> SET)");

    // 1. Wait until a character arrives in the serial buffer
    while (Serial.available() == 0) {
      // Empty loop: blocks the program here
    }

    // 2. Clear the entire serial buffer (consumes the Enter key)
    while (Serial.available() > 0) {
      Serial.read(); 
      switchRelay(); // Perform switching
    }
  }
}