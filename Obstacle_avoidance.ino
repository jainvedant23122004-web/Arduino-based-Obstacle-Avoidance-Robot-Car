// Ultrasonic sensor pins
const int trigPin = 9;
const int echoPin = 10;

// Left motor pins
const int ENA = 5;
const int IN1 = 2;
const int IN2 = 3;

// Right motor pins
const int ENB = 6;
const int IN3 = 4;
const int IN4 = 7;

// Configuration
const int obstacleThreshold = 20; // cm
const int normalSpeed = 150;
const int turningSpeed = 220;
const int reducedSpeed = 80;

// Initialize hardware
void setup() {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    Serial.begin(9600);
    stopVehicle();
}

// Measure distance using ultrasonic sensor
float getDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    unsigned long duration = pulseIn(
        echoPin, HIGH, 30000UL
    );

    if (duration == 0) {
        return -1;
    }

    return duration * 0.0343 / 2.0;
}

// Move both wheels forward at specified speeds
void setMotorSpeed(int leftSpeed, int rightSpeed) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    analogWrite(ENA, leftSpeed);
    analogWrite(ENB, rightSpeed);
}

// Move straight
void moveForward() {
    setMotorSpeed(normalSpeed, normalSpeed);
}

// Turn right by increasing left wheel speed
void turnRight() {
    setMotorSpeed(turningSpeed, reducedSpeed);
}

// Turn left by increasing right wheel speed
void turnLeft() {
    setMotorSpeed(reducedSpeed, turningSpeed);
}

// Stop vehicle
void stopVehicle() {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

// Main autonomous control loop
void loop() {
    float distance = getDistance();

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance < 0) {
        // Stop if no valid sensor reading is received
        stopVehicle();
    }
    else if (distance <= obstacleThreshold) {
        turnRight();
        delay(300);
    }
    else {
        moveForward();
    }

    delay(60);
}
