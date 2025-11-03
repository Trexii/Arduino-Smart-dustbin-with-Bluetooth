#include <AFMotor.h>       // Adafruit Motor Shield library
#include <Servo.h>         // Servo library for controlling servo through shield

Servo servo;               // Servo instance for controlling dustbin lid
int trigPin = A0;          // Ultrasonic sensor trigger pin for proximity detection
int echoPin = A1;          // Ultrasonic sensor echo pin for proximity detection
int trigPin2 = A2;         // Ultrasonic sensor trigger pin for bin fill level
int echoPin2 = A3;         // Ultrasonic sensor echo pin for bin fill level
int led = 10;              // LED pin to indicate detection

long duration, dist, duration2, dist2;
long aver[3];              // Array for averaging distance measurements
int openCount = 0;         // Counter for the number of times the lid is opened
const int binHeight = 15;  // Dustbin height in cm
int fillPercent = 0;       // Variable to store bin fill level in percentage

void slowMotorMove(Servo s, int i, int f, int del) {
    servo.attach(9); 
    for (int pos = i; pos != f; pos += (f > i ? 1 : -1)) {
        s.write(pos);
        delay(del);        // Slow movement by increasing delay
    }
    servo.detach();        // Detach to avoid power draw when inactive
}

void setup() {
    Serial.begin(9600);
    pinMode(trigPin, OUTPUT);  
    pinMode(echoPin, INPUT);  
    pinMode(trigPin2, OUTPUT);  
    pinMode(echoPin2, INPUT);  
    pinMode(led, OUTPUT);   // LED to indicate object detection
    servo.write(140);       // Initialize with the lid closed (adjusted position)
    delay(200);
    servo.detach();         // Detach to avoid power draw on servo when inactive
}

void measureProximity() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(15);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    dist = (duration / 2) / 29.1;
}

void measureFillLevel() {
    digitalWrite(trigPin2, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin2, HIGH);
    delayMicroseconds(15);
    digitalWrite(trigPin2, LOW);
    duration2 = pulseIn(echoPin2, HIGH);
    dist2 = (duration2 / 2) / 29.1;
}

void loop() {
    // Proximity sensor measurement
    for (int i = 0; i < 3; i++) {
        measureProximity();                
        aver[i] = dist;
        delay(5);
    }
    dist = (aver[0] + aver[1] + aver[2]) / 3;

    // Display proximity distance
    Serial.print("Distance to Object: ");
    Serial.print(dist);
    Serial.println(" cm");

    if (dist < 30) {                      // Object detected near bin
        digitalWrite(led, HIGH);          // Turn on LED
        servo.attach(9);                  // Attach servo
        servo.write(140);                 // Open lid
        delay(2000);                      // Keep the lid open for 2 seconds

        // Measure fill level while the lid is open and keep the lid open as long as an object is detected inside the bin
        while (dist2 < 30) {
            measureFillLevel();           // Check fill sensor during lid open time
            delay(500);
        }

        openCount++;                      // Increment open count
        Serial.print("Dustbin Open Count: ");
        Serial.println(openCount);

        measureProximity();  // Check if object has moved away
        measureFillLevel();  // Check if object is still inside the bin

        // Lid will only close if both proximity and fill sensors detect no object
        if (dist >= 30 && dist2 >= 30) {   
            slowMotorMove(servo, 140, 0, 10);   // Slow close with smaller delay
            digitalWrite(led, LOW);             // Turn off LED

            // Measure and calculate fill percentage once the lid is closed
            measureFillLevel();
            fillPercent = 100 - (dist2 * 100 / binHeight);  // Inverse because closer distance means more fill
            Serial.print("Dustbin Fill Level: ");
            Serial.print(fillPercent);
            Serial.println(" %");
        }
    } else {
        digitalWrite(led, LOW);  // Turn off LED if no object detected
    }

    // Bluetooth data for remote monitoring
    Serial.print("Fill Level: ");
    Serial.print(fillPercent);
    Serial.print(" % | Open Count: ");
    Serial.println(openCount);

    delay(500);  // Delay to avoid rapid re-triggering
}
