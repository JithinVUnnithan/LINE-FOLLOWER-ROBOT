/*
  Simple two-sensor line follower for Arduino
  Wiring example:
  LEFT_SENSOR -> digital pin 8
  RIGHT_SENSOR -> digital pin 9
  Left motor: ENA (PWM) -> 5, IN1 -> 2, IN2 -> 3
  Right motor: ENB (PWM) -> 6, IN3 -> 4, IN4 -> 7
*/

const int LEFT_SENSOR_PIN = 8;
const int RIGHT_SENSOR_PIN = 9;

// Motor pins
const int ENA = 5;  // left PWM
const int IN1 = 2;
const int IN2 = 3;

const int ENB = 6;  // right PWM
const int IN3 = 4;
const int IN4 = 7;

const int BASE_SPEED = 200; // 0-255, adjust to your motors and battery

// If your IR sensors output HIGH on line and LOW
// on background, set false.
// If they output LOW on line (black) and HIGH on
// background (white), set true.
const bool SENSOR_INVERT = true; // true = sensor gives LOW when on black line

void setup() {
  pinMode(LEFT_SENSOR_PIN, INPUT);
  pinMode(RIGHT_SENSOR_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // stop motors at start
  stopMotors();
}

void loop() {
  bool leftOnLine = readSensor(LEFT_SENSOR_PIN);
  bool rightOnLine = readSensor(RIGHT_SENSOR_PIN);

  // Decision logic:
  // both on line -> go forward
  // left on line only -> turn left (i.e. slow left or reverse right)
  // right on line only -> turn right
  // none on line -> maybe lost: stop or search
  // (here we stop briefly)

  if (leftOnLine && rightOnLine) {
    forward(BASE_SPEED);
  }
  else if (leftOnLine && !rightOnLine) {
    // veer left: slow right or reverse right for sharper turn
    // Here we slow right and keep left moderate

    analogWrite(ENA, BASE_SPEED - 80); // left slower
    analogWrite(ENB, BASE_SPEED);      // right normal

    driveLeftForward();
    driveRightForward();
  }
  else if (!leftOnLine && rightOnLine) {
    // veer right

    analogWrite(ENA, BASE_SPEED);
    analogWrite(ENB, BASE_SPEED - 80);

    driveLeftForward();
    driveRightForward();
  }
  else {
    // lost the line - stop briefly then try small pivot
    stopMotors();
    delay(50);

    // try small pivot to find line (simple strategy)
    pivotRight(150); // try turning right briefly
    delay(100);
  }
}

// Helper: read sensor and apply invert setting
bool readSensor(int pin) {
  int v = digitalRead(pin);

  if (SENSOR_INVERT)
    return (v == LOW);  // LOW means on black
  else
    return (v == HIGH); // HIGH means on black
}

// Motor control helpers
void forward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  driveLeftForward();
  driveRightForward();
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void driveLeftForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void driveLeftBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void driveRightForward() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void driveRightBackward() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void pivotRight(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  driveLeftForward();
  driveRightBackward();
}

void pivotLeft(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  driveLeftBackward();
  driveRightForward();
}
