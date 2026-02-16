// Pin connected to the analog photoresistor
#define PHOTORESISTOR_PIN A0

String lightStatus; // Variable to hold "OPEN" or "CLOSED"

void setup() {
    Serial.begin(9600); // Start serial communication
    pinMode(PHOTORESISTOR_PIN, INPUT);
}

void loop() {
    int lightValue = analogRead(PHOTORESISTOR_PIN); // Read analog value

    // Map the light sensor value to a 0-10 scale for better readability
    float lightLevel = map(lightValue, 0, 1023, 0, 10); 

    Serial.print("Light Level: ");
    Serial.println(lightLevel);

    if (lightLevel >= 8.5) {  // Super bright - CLOSED
        lightStatus = "CLOSED";
    } else if (lightLevel >= 3 && lightLevel < 8.5) { // Light, but not direct sun - OPEN
        lightStatus = "OPEN";
    } else { // Dark - CLOSED
        lightStatus = "CLOSED";
    }

    Serial.print("Status: ");
    Serial.println(lightStatus);

    delay(10000); // Delay 10 seconds for readability and stability
}
