#include <Servo.h>
#include <IRremote.hpp>

const int trigPin = 7;
const int echoPin = 8;
const int servoPin = 6;
const int buzzerPin = 3;
const int ledPin = 13;
const int redPin   = 9;
const int greenPin = 10;
const int bluePin  = 11;
const int irPin = 5;
#define RED_CODE   4077715200
#define GREEN_CODE 3877175040
#define BLUE_CODE  2707357440
Servo myservo;
int currentR = 255;
int currentG = 0;
int currentB = 0;

long readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  return duration * 0.01723;
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(irPin, ENABLE_LED_FEEDBACK);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  myservo.attach(servoPin);
  analogWrite(redPin, 0);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, 0);
  digitalWrite(buzzerPin,LOW);
}
void loop() {
  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;
    if (code == RED_CODE) {
      Serial.println("Red signal detected");
      currentR = 255; currentG = 0; currentB = 0;
    }
    else if (code == GREEN_CODE) {
      Serial.println("Green signal detected");
      currentR = 0; currentG = 255; currentB = 0;
    }
    else if (code == BLUE_CODE) {
      Serial.println("Blue signal detected");
      currentR = 0; currentG = 0; currentB = 255;
    }
    IrReceiver.resume();
  }
  long dist = readDistance();
  if (dist > 0 && dist < 30) {
    Serial.print("Distance: ");
    Serial.println(dist);

    digitalWrite(ledPin, HIGH);
    
    analogWrite(redPin, currentR);
    analogWrite(greenPin, currentG);
    analogWrite(bluePin, currentB);
    digitalWrite(buzzerPin, HIGH);
    delay(150);
    digitalWrite(buzzerPin, LOW);

    for (int pos = 0; pos <= 120; pos++) {
      myservo.write(pos);
      delay(12);
    }
    for (int pos = 120; pos >= 0; pos--) {
      myservo.write(pos);
      delay(12);
    }
    digitalWrite(buzzerPin, HIGH);
    delay(150);
    digitalWrite(buzzerPin, LOW);
    analogWrite(redPin, 0);
    analogWrite(greenPin, 0);
    analogWrite(bluePin, 0);
    digitalWrite(ledPin, LOW);
  }

  delay(50);
}