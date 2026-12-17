const int trigPin = 7;
const int echoPin = 6;

const int led = 12;
const int buzzer = 8;
const int vibration = 9;

long duration;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(vibration, OUTPUT);
}

void loop() {

  // Ultrasonic trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance < 50 && distance > 0) {

    digitalWrite(led, HIGH);

    tone(buzzer, 1000);   // FIXED
    digitalWrite(vibration, HIGH);

  } else {

    digitalWrite(led, LOW);

    noTone(buzzer);       // FIXED
    digitalWrite(vibration, LOW);
  }

  delay(200);
}


