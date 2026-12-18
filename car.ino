#include <Servo.h>
#include <TimerOne.h>

// Pins of motor 1
#define mpin00 5
#define mpin01 6

// Pins of motor 2
#define mpin10 3
#define mpin11 11

// Pins of distance sensor
#define spintrig 7
#define spinecho 4

float sduration = 0;
float distance = 0; 

Servo srv;

const int BUZZER_PIN = 2; 

int speed = 0;
int x = 127;
int y = 127;
int forward = 0;
int left = 0;
int right = 0;

bool readSpeed = false;
bool readX = false;
bool readY = false;
bool isCollision = false;

bool timerFlag = false;

void setup() {
    // configuration of motor pins as output, initially 0
    digitalWrite(mpin00, 0);
    digitalWrite(mpin01, 0);
    digitalWrite(mpin10, 0);
    digitalWrite(mpin11, 0);

    pinMode (mpin00, OUTPUT);
    pinMode (mpin01, OUTPUT);
    pinMode (mpin10, OUTPUT);
    pinMode (mpin11, OUTPUT);

    // configuration of distance sensor
    pinMode (spintrig, OUTPUT);
    pinMode (spinecho, INPUT);

    // LED pin
    pinMode(13, OUTPUT);

    Serial.begin(9600);

    Timer1.initialize(5000000);
    Timer1.attachInterrupt(timerFunc);
}

float getDistanceCm() {
    digitalWrite(spintrig, LOW); // Refference setup
    delayMicroseconds(2);

    digitalWrite(spintrig, HIGH); // Send pulse
    delayMicroseconds(10);
    digitalWrite(spintrig, LOW);

    unsigned long duration = pulseIn(spinecho, HIGH, 30000); // get return duration

    if (duration == 0) {
        return -1.0;
    }

    return (duration * 0.0343) / 2.0; // conversion from time to distance in cm
}

void StartMotor (int m1, int m2, int forward, int speed)
{
    if (speed==0) // stop
    {
        digitalWrite(m1, 0);
        digitalWrite(m2, 0);
    }
    else
    {
        if (forward)
        {
            digitalWrite(m2, 0);
            analogWrite(m1, speed); // use PWM
        }
        else
        {
            digitalWrite(m1, 0);
            analogWrite(m2, speed);
        }
    }
}

// Safety function
// Commands motors to stop, then delays
void delayStopped(int ms)
{
    StartMotor (mpin00, mpin01, 0, 0);
    StartMotor (mpin10, mpin11, 0, 0);
    delay(ms);
}

void loop() {
    float distance = getDistanceCm();

    // Check for collision
    if (distance < 10.0f && distance > 0.0f) {
        if (!isCollision) {
            Serial.println("Collision detected!");
            tone(BUZZER_PIN, 196, 1000);
            isCollision = true;
            Timer1.stop();
            timerFlag = true;
            delayStopped(10);
        }
    } else 
        if (isCollision)
        {
            isCollision = false;
            Timer1.start();
            delay(10);
        }
    // Message itself doesnt really matter

    // Set dirrections
    // forward = 0; backward = 1023 for X
    // left = 0; right = 1023 for Y
    if (x >= 155) 
        forward = 0;
    else if (x <= 100)
        forward = 1;
    
    if (y <= 64)
    {
        left = 0;
        right = 1;
    } else if (y >= 192)
    {
        left = 1;
        right = 0;
    } else {
        left = 0;
        right = 0;
    }

    delay(50);
} 

void serialEvent() {
    // Read the inputs from the control board
    while (Serial.available()) {
        if (readSpeed) {
            readSpeed = false;
            speed = (int)Serial.read();
        }
        else if (readX) {
            readX = false;
            x = (int)Serial.read();
        }
        else if (readY) {
            readY = false;
            y = (int)Serial.read();
        }
        else {
            char r = (char)Serial.read();
            if (r == 's')
                readSpeed = true;
            if (r == 'x')
                readX = true;
            if (r == 'y')
                readY = true;
        }
    }
}

void timerFunc(void)
{
    if (timerFlag) 
        timerFlag = false;
    else {
        StartMotor(mpin00, mpin01, forward ^ left, speed);
        StartMotor(mpin10, mpin11, forward ^ right, speed);
    }
}