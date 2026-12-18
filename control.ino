// Pin Declaration
const int POTENTIOMETER_PIN = A8;
const int X_AXIS_PIN  = A0;
const int Y_AXIS_PIN  = A1;
const int BUZZER_PIN = 8; 

// Important values
int potential = 0;
int speed = 0;
int x = 0;
int y = 0;
bool pressed = false;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial1.begin(9600);
  pinMode(POTENTIOMETER_PIN, INPUT);
  pinMode(X_AXIS_PIN, INPUT);
  pinMode(Y_AXIS_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // get potentiometer inputs
  potential = analogRead(POTENTIOMETER_PIN);

  // from 0-1023 range to 0-255 range
  speed = potential /4;

  // get direction from joystick
  x = analogRead(X_AXIS_PIN);
  y = analogRead(Y_AXIS_PIN);


  x/=4;
  y/=4;
  // Send necessary data
  Serial1.write("s");
  Serial1.write((uint8_t)speed);
  Serial1.write("x");
  Serial1.write((uint8_t)x);
  Serial1.write("y");
  Serial1.write((uint8_t)y);

  delay(50);
}

void serialEvent1() {
  // Message was sent; it means collision was detected
  if (Serial1.available()) {
    while (Serial1.available())
      char useless = Serial1.read(); // Empties the buffer

    tone(BUZZER_PIN, 262, 1000); // Play note for one second - handshake 
    Serial.println("Collision detected");
  }
}
