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

void setup() {
    Serial.begin(9600);
    servo.attach(9);       // Attach the servo to SERVO1 on Adafruit Motor Shield (pin 9)
    pinMode(trigPin, OUTPUT);  
    pinMode(echoPin, INPUT);  
    pinMode(trigPin2, OUTPUT);  
    pinMode(echoPin2, INPUT);  
    pinMode(led, OUTPUT);   // LED to indicate object detection
    servo.write(140);       // Initialize with the lid closed (adjusted position)
    delay(100);
    servo.detach();         // Detach to avoid power draw on servo when inactive
}

void measureProximity() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(15);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);   // Measure pulse duration for proximity
    dist = (duration / 2) / 29.1;        // Convert duration to distance in cm
}

void measureFillLevel() {
    digitalWrite(trigPin2, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin2, HIGH);
    delayMicroseconds(15);
    digitalWrite(trigPin2, LOW);
    duration2 = pulseIn(echoPin2, HIGH); // Measure pulse duration for fill level
    dist2 = (duration2 / 2) / 29.1;      // Convert duration to distance in cm
}

void loop() {
    // Proximity sensor measurement (detects object near the bin)
    for (int i = 0; i <= 2; i++) {      // Average distance measurements
        measureProximity();                
        aver[i] = dist;
        delay(5);
    }
    dist = (aver[0] + aver[1] + aver[2]) / 3;

    // Fill level measurement (detects space left in bin)
    measureFillLevel();

    // Display proximity distance in Serial Monitor
    Serial.print("Distance to Object: ");
    Serial.print(dist);
    Serial.println(" cm");

    // Display bin fill level in Serial Monitor
    Serial.print("Dustbin Fill Level: ");
    Serial.print(dist2);
    Serial.println(" cm");

    if (dist < 30) {                    // If object is within 30 cm
        digitalWrite(led, HIGH);        // Turn on LED to indicate detection
        servo.attach(9);                // Reattach servo to control lid
        servo.write(140);               // Open the lid (adjusted position)
        delay(3000);                    // Keep the lid open for 3 seconds

        // Increment open count and show via Serial/Bluetooth
        openCount++;
        Serial.print("Dustbin Open Count: ");
        Serial.println(openCount);

        // Check if the object is still near after the delay
        measureProximity();
        if (dist >= 30) {               // Only close the lid if object moved away
            servo.write(0);             // Close the lid (adjusted position)
            delay(1000);
            servo.detach();             // Detach servo to save power
            digitalWrite(led, LOW);     // Turn off LED when no object is detected
        }
    } else {
        digitalWrite(led, LOW);         // Turn off LED when no object is detected
    }

    // Send data to Bluetooth serial for remote monitoring
    Serial.print("Fill Level: ");
    Serial.print(dist2);
    Serial.print(" cm | Open Count: ");
    Serial.println(openCount);

    delay(500);  // Delay to avoid rapid re-triggering
}
