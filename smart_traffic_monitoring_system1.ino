int redPin = 9;
int greenPin = 10;
int bluePin = 11;
int buzzer = 8;

int sigPin = 5;

long duration;
int distance;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(sigPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Send trigger pulse (ZITANGA OUT PUT)
  pinMode(sigPin, OUTPUT);
  digitalWrite(sigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(sigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(sigPin, LOW);

  // Switch to input to read echo(IZAJYA YAKIRA INPUT)
  pinMode(sigPin, INPUT);
  duration = pulseIn(sigPin, HIGH);

  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // Distance-based behavior
  if (distance < 10) {
    setColor(255, 0, 0);
    tone(buzzer, 1000);
    delay(100);
  }
  else if (distance < 20) {
    setColor(255, 255, 0);
    tone(buzzer, 700);
    delay(300);
  }
  else if (distance < 40) {
    setColor(0, 255, 0);
    tone(buzzer, 400);
    delay(600);
  }
  else {
    setColor(0, 0, 255);
    noTone(buzzer);
    delay(500);
  }
}

void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}