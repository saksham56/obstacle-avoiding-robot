#include <Servo.h>

// -------- ULTRASONIC --------
#define trigPin 3
#define echoPin 2

// -------- MOTOR DRIVER --------
#define IN1 9
#define IN2 10
#define IN3 7
#define IN4 8

#define ENA 11
#define ENB 6

// -------- SERVO --------
#define servoPin 5
Servo myServo;

// -------- SPEED --------
int speedLeft = 155;   // lower = slower (0-255)
int speedRight = 130;

// -------- SETUP --------
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(70);

  stopCar();
  delay(1000);
  Serial.begin(9600);
}

// -------- LOOP --------
void loop() {

  int frontDist = getDistance();
  Serial.println(frontDist);

  if (frontDist > 35) {   // stops when closer than 35 cm
    forward();
  } 
  else {

    // 🛑 STOP
    stopCar();
    delay(100);

    // ⬅ SMALL BACKWARD (create turning space)
    backward();
    delay(350);   // adjust if needed (200–400)

    stopCar();
    delay(100);

    // 🔍 SCAN LEFT & RIGHT
    int rightDist = lookRight();
    int leftDist  = lookLeft();

    delay(100);

    // ↪ DECIDE DIRECTION
    if (rightDist > leftDist) {
      turnRight();
    } else {
      turnLeft();
    }

    stopCar();
    delay(100);
  }
}

// -------- ULTRASONIC --------
int readOnce() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 200;
  return duration * 0.034 / 2;
}

// take 3 readings and use the middle one (ignores one false reading)
int getDistance() {
  int a = readOnce();
  delay(40);
  int b = readOnce();
  delay(40);
  int c = readOnce();
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

// -------- SCAN SERVO --------
int lookRight() {
  myServo.write(10);
  delay(300);
  int d = getDistance();
  myServo.write(70);
  delay(200);
  return d;
}

int lookLeft() {
  myServo.write(170);
  delay(300);
  int d = getDistance();
  myServo.write(70);
  delay(200);
  return d;
}

// -------- MOVEMENTS --------
void forward() {
  analogWrite(ENA, speedRight);
  analogWrite(ENB, speedLeft);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, speedRight);
  analogWrite(ENB, speedLeft);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnRight() {
  analogWrite(ENA, speedRight);
  analogWrite(ENB, speedLeft);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  delay(400);
}

void turnLeft() {
  analogWrite(ENA, speedRight);
  analogWrite(ENB, speedLeft);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  delay(400);
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}