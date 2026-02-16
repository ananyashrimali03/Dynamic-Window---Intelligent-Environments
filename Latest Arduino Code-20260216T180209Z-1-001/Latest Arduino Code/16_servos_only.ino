#include <Servo.h>

#define NUM_SERVOS 16

// Create an array of servo objects
Servo servos[NUM_SERVOS];

// Define servo pin assignments
int servoPins[NUM_SERVOS] = {3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33};

// Function to move the servo slowly
void moveServoSlowly(Servo &servo, int targetAngle) {
    int currentAngle = servo.read();
    int step = (targetAngle > currentAngle) ? 1 : -1;

    for (int angle = currentAngle; angle != targetAngle; angle += step) {
        servo.write(angle);
        delay(15);  // Adjust this delay to control the speed
    }
}

void setup() {
    Serial.begin(9600);
    Serial.println("Enter a command (e.g., 1o, 1c, 2o, 2c ... 16o, 16c) to move the corresponding servo.");

    // Attach each servo to its respective pin
    for (int i = 0; i < NUM_SERVOS; i++) {
        servos[i].attach(servoPins[i]);
    }
}

void loop() {
    if (Serial.available() > 0) {
        String input = Serial.readString();
        input.trim();  // Remove any extra spaces or newline characters

        // Extract the servo number and command (open/close)
        if (input.length() >= 2 && input.length() <= 3) {
            int servoIndex = input.substring(0, input.length() - 1).toInt() - 1;  // Convert input to servo index
            char command = input.charAt(input.length() - 1);

            if (servoIndex >= 0 && servoIndex < NUM_SERVOS) {
                if (command == 'o') {
                    Serial.print("Moving Servo ");
                    Serial.print(servoIndex + 1);
                    Serial.println(" to 90 degrees.");
                    moveServoSlowly(servos[servoIndex], 90);
                } else if (command == 'c') {
                    Serial.print("Moving Servo ");
                    Serial.print(servoIndex + 1);
                    Serial.println(" back to 0 degrees.");
                    moveServoSlowly(servos[servoIndex], 0);
                } else {
                    Serial.println("Invalid command! Use 'o' for open (90°) and 'c' for close (0°).");
                }
            } else {
                Serial.println("Invalid servo number! Enter a number between 1 and 16.");
            }
        } else {
            Serial.println("Invalid input format! Use '1o' to open Servo 1 or '1c' to close it.");
        }
    }
}
