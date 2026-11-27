// Pin Declaration
const int POTENTIOMETER_PIN = A8;
const int X_AXIS_PIN  = A0;
const int Y_AXIS_PIN  = A1;
const int JOY_BTN_PIN = 21; // currently no functionality
const int BUZZER_PIN = 8; 
const int MAX_SPEED = 0; // to be changed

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
  pinMode(JOY_BTN_PIN, INPUT_PULLUP); // currently no functionality
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // get potentiometer inputs
  potential = analogRead(POTENTIOMETER_PIN);

  // map potential value
  speed = potential * MAX_SPEED / 1023;

  // get direction from joystick
  x = analogRead(X_AXIS_PIN);
  y = analogRead(Y_AXIS_PIN);
  pressed = (digitalRead(JOY_BTN_PIN) == LOW); // currently no functionality

  // Send necessary data
  Serial1.print("p");
  Serial1.print(potential);
  Serial1.print("d");
  Serial1.print("x");
  Serial1.print(x);
  Serial1.print("y");
  Serial1.println(y);
}

void serialEvent1() {
  // Message was sent; it means collision was detected
  tone(BUZZER_PIN, 262, 1000); // Play note for one second - handshake 
  Serial.println("Collision detected");
}
