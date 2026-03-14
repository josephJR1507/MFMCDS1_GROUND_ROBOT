#include <Arduino.h>
#include <Wire.h>
#include <Servo.h>

#define SLAVE_ADDRESS 8

// Motor pins
#define ENA 5
#define IN1 6
#define IN2 7
#define ENB 9
#define IN3 10
#define IN4 11

// Ultrasonic
#define trigPin 12
#define echoPin 13

// Servo
#define servoPin 3

Servo scanner;

long duration;
int distance;

char command = 'S';
bool autonomous = false;

// -------- MOTOR FUNCTIONS --------

void forward() {
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
  analogWrite(ENA,180);
  analogWrite(ENB,180);
}

void backward() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
}

void left() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
}

void right() {
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
}

void stopRobot() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);
}

// -------- ULTRASONIC --------

int getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}

// -------- I2C RECEIVE --------

void receiveEvent(int bytes) {

  command = Wire.read();

  if(command == 'A')
    autonomous = true;
  else
    autonomous = false;
}

// -------- SETUP --------

void setup() {

  Wire.begin(SLAVE_ADDRESS);
  Wire.onReceive(receiveEvent);

  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  pinMode(ENA,OUTPUT);
  pinMode(ENB,OUTPUT);

  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);

  scanner.attach(servoPin);
  scanner.write(90);

  Serial.begin(9600);
}

// -------- LOOP --------

void loop() {

  if(autonomous){

    distance = getDistance();

    if(distance > 20){
      forward();
    }
    else{
      stopRobot();
      delay(300);

      scanner.write(150);
      delay(500);
      int leftDist = getDistance();

      scanner.write(30);
      delay(500);
      int rightDist = getDistance();

      scanner.write(90);

      if(leftDist > rightDist)
        left();
      else
        right();

      delay(400);
    }

  }

  else{

    switch(command){

      case 'F':
        forward();
        break;

      case 'B':
        backward();
        break;

      case 'L':
        left();
        break;

      case 'R':
        right();
        break;

      case 'S':
        stopRobot();
        break;
    }

  }

}

void someFunction(int num) {
}