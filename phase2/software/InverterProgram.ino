// INPUT PINS
const int Pbrake_SW = DIN_1;          // Parking brake switch
const int DeckMotors_SW = DIN_2;      // Deck motors switch  
const int Key_SW = DIN_3;             // Key switch
const int Seat_SW = DIN_4;            // Seat switch

// OUTPUT PINS  
const int Pbrake_Enable = DOUT_1;            // Parking brake enable
const int Inv1_DeckMotor_Enable = DOUT_2;    // Inverter 1 - Deck motor
const int Inv2_DeckMotor_Enable = DOUT_3;    // Inverter 2 - Deck motor
const int Inv3_DriveMotor_Enable = DOUT_4;   // Inverter 3 - Drive motor
const int Inv4_DriveMotor_Enable = DOUT_5;   // Inverter 4 - Drive motor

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
  bool pbrakeState = digitalRead(Pbrake_SW);
  bool deckMotorState = digitalRead(DeckMotors_SW);
  bool keyState = digitalRead(Key_SW);
  bool seatState = digitalRead(Seat_SW);

  // AND OPERATION
  digitalWrite(Pbrake_Enable, LOW); // Parking brake on when system is operational

  bool deckMotor_Enable = !pbrakeState && deckMotorState && keyState && seatState;
  digitalWrite(Inv1_DeckMotor_Enable, deckMotor_Enable);
  digitalWrite(Inv2_DeckMotor_Enable, deckMotor_Enable);
 
  bool driveMotor_Enable = !pbrakeState && keyState && seatState;
  digitalWrite(Inv3_DriveMotor_Enable, driveMotor_Enable);
  digitalWrite(Inv4_DriveMotor_Enable, driveMotor_Enable);

  // Emergency Stop for both conditions
  if(seatState == false || keyState == false) 
  {
    // Emergency Stop
    digitalWrite(deckMotor_Enable, LOW);
    digitalWrite(driveMotor_Enable, LOW);
    digitalWrite(Pbrake_Enable, HIGH);
    return; // Exit immediately
  }
}

void loop() 
{
  // run control outputs
  controlOutputs();

  // add delay if needed (for stability)
  
}