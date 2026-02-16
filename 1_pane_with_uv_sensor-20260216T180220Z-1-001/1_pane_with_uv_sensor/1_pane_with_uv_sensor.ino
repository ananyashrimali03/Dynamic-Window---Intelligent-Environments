#include <Servo.h> // Include the Servo library

Servo servos[4]; // Create an array for four Servo objects

const int SERVO_PINS[4] = {9, 10, 11, 12}; // Pins connected to the servo signal wires
const int UV_SENSOR_PIN = A0; // Analog pin for UV sensor

void setup() {
    for (int i = 0; i < 4; i++) {
        servos[i].attach(SERVO_PINS[i]); // Attach each servo to its respective pin
        servos[i].write(0); // Start each servo at 0 degrees
    }

    delay(1000); // Delay for stability

    for (int i = 0; i < 4; i++) {
        servos[i].write(90); // Move each servo to 90 degrees
        delay(500); // Offset each movement by 0.5 seconds
    }
}

void loop() {
    int uvValue = analogRead(UV_SENSOR_PIN); // Read UV sensor value
    float voltage = uvValue * (5.0 / 1023.0); // Convert to voltage

    int angle = 0; // Default angle
    if (voltage > 0 && voltage <= 5.0) {
        angle = 90; // Set angle to 90 if UV is between 1-5
    }

    for (int i = 0; i < 4; i++) {
        servos[i].write(angle); // Move each servo accordingly
        delay(500); // Offset each movement by 0.5 seconds
    }
}
