#include <Servo.h>

#define NUM_SERVOS 16  // Number of servos
#define PHOTORESISTOR_PIN A0  // Pin for the photoresistor

Servo servos[NUM_SERVOS];  // Servo array
int servoPins[NUM_SERVOS] = {3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33};  // Servo pin assignments

String lightStatus;  // Variable to hold "OPEN" or "CLOSED"

void setup() {
    Serial.begin(9600);  // Start serial communication
    pinMode(PHOTORESISTOR_PIN, INPUT); // Setup photoresistor

    // Attach servos to pins
    for (int i = 0; i < NUM_SERVOS; i++) {
        servos[i].attach(servoPins[i]);
    }
}

// Function to move all servos slowly
void moveAllServos(int targetAngle) {
    for (int i = 0; i < NUM_SERVOS; i++) {
        int currentAngle = servos[i].read();
        int step = (targetAngle > currentAngle) ? 1 : -1;

        for (int angle = currentAngle; angle != targetAngle; angle += step) {
            servos[i].write(angle);
            delay(5); // Slow movement
        }

        servos[i].write(targetAngle);
    }
}

void loop() {
    int lightValue = analogRead(PHOTORESISTOR_PIN); // Read photoresistor value
    float lightLevel = map(lightValue, 0, 1023, 0, 10);  // Scale to 0-10

    Serial.print("Light Level: ");
    Serial.println(lightLevel);

    // Determine open/close based on light level
    if (lightLevel >= 8.5) {  
        lightStatus = "CLOSED"; // Too bright → close servos
    } else if (lightLevel >= 3 && lightLevel < 8.5) { 
        lightStatus = "OPEN";  // Medium light → open servos
    } else {  
        lightStatus = "CLOSED";  // Dark → close servos
    }

    Serial.print("Status: ");
    Serial.println(lightStatus);

    // Move servos based on light status
    if (lightStatus == "OPEN") {
        moveAllServos(90);
    } else {
        moveAllServos(0);
    }

    delay(10000);  // Wait 10 seconds before checking light level again
}
