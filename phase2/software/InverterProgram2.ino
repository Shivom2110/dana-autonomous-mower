
// INPUT PINS
const int Pbrake_SW = 2;          // Parking brake switch
const int DeckMotors_SW = 3;      // Deck motors switch  
const int Key_SW = 4;             // Key switch
const int Seat_SW = 5;            // Seat switch

// OUTPUT PINS  
const int Pbrake_Enable = 6;            // Parking brake enable
const int Inv1_DeckMotor_Enable = 7;    // Inverter 1 - Deck motor
const int Inv2_DeckMotor_Enable = 8;    // Inverter 2 - Deck motor
const int Inv3_DriveMotor_Enable = 9;   // Inverter 3 - Drive motor
const int Inv4_DriveMotor_Enable = 10;   // Inverter 4 - Drive motor
 
// Toggle states
bool pbrakeToggleState = false;
bool deckMotorToggleState = false;

void setup() 
{
  // Initialize INPUT pins
  pinMode(Pbrake_SW, INPUT);
  pinMode(DeckMotors_SW, INPUT);
  pinMode(Key_SW, INPUT);
  pinMode(Seat_SW, INPUT);
  
  // Initialize OUTPUT pins
  pinMode(Pbrake_Enable, OUTPUT);
  pinMode(Inv1_DeckMotor_Enable, OUTPUT);
  pinMode(Inv2_DeckMotor_Enable, OUTPUT);
  pinMode(Inv3_DriveMotor_Enable, OUTPUT);
  pinMode(Inv4_DriveMotor_Enable, OUTPUT);

  // Initialize outputs OFF
  digitalWrite(Pbrake_Enable, LOW);
  digitalWrite(Inv1_DeckMotor_Enable, LOW);
  digitalWrite(Inv2_DeckMotor_Enable, LOW);
  digitalWrite(Inv3_DriveMotor_Enable, LOW);
  digitalWrite(Inv4_DriveMotor_Enable, LOW);

}

void controlOutputs() 
{
  // Read input states
  bool keyState = digitalRead(Key_SW);
  bool seatState = digitalRead(Seat_SW);

  bool pbrakeEnabled = pbrakeToggleState && keyState;
  digitalWrite(Pbrake_Enable, pbrakeEnabled);

  bool deckMotor_Enable = !pbrakeToggleState && deckMotorToggleState && keyState && seatState;
  digitalWrite(Inv1_DeckMotor_Enable, deckMotor_Enable);
  digitalWrite(Inv2_DeckMotor_Enable, deckMotor_Enable);
 
  bool driveMotor_Enable = !pbrakeToggleState && keyState && seatState;
  digitalWrite(Inv3_DriveMotor_Enable, driveMotor_Enable);
  digitalWrite(Inv4_DriveMotor_Enable, driveMotor_Enable);

  // Emergency Stop override - highest priority
  if(!seatState || !keyState) 
  {
    // Emergency Stop - override everything
    digitalWrite(Pbrake_Enable, HIGH);  // Engage parking brake
    digitalWrite(Inv1_DeckMotor_Enable, LOW);
    digitalWrite(Inv2_DeckMotor_Enable, LOW);
    digitalWrite(Inv3_DriveMotor_Enable, LOW);
    digitalWrite(Inv4_DriveMotor_Enable, LOW);
    
    // Reset toggle states for safety
    pbrakeToggleState = true;  // Auto-engage parking brake in emergency
    deckMotorToggleState = false;  // Turn off deck motors
  }
}

void loop() 
{
 // Check Pbrake switch toggle
  if (digitalRead(Pbrake_SW) == HIGH) 
  {
    while (digitalRead(Pbrake_SW) == HIGH) 
    {
      delay(10); // Wait for button release
    }
    pbrakeToggleState = !pbrakeToggleState; // Toggle state
  }

  // Check Deck Motor switch toggle
  if (digitalRead(DeckMotors_SW) == HIGH) 
  {
    while (digitalRead(DeckMotors_SW) == HIGH) 
    {
      delay(10); // Wait for button release
    }
    deckMotorToggleState = !deckMotorToggleState; // Toggle state
  }

  // run control outputs
  controlOutputs();
  
  // add delay if needed (for stability)

}