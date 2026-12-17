// Pin assignments matching the Tinkercad circuit (Surprising Kup-Krunk)
const int TRIG_PIN = 7;       // DIST100 (HC-SR04): Trigger pin
const int ECHO_PIN = 6;       // DIST100 (HC-SR04): Echo pin

const int BUZZER_PIN = 8;     // PIEZO100: Piezo alert buzzer
const int VIBRATION_PIN = 9;  // M50: Vibration motor
const int LED_PIN = 12;       // D1: Red LED (via R1 1k resistor)

const int ALERT_DISTANCE_CM = 50;
const int URGENT_DISTANCE_CM = 20;

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000UL); // 30 ms timeout (~5 m max)
  if (duration == 0) {
    return -1;
  }
  return (duration * 343L) / 20000L;
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(VIBRATION_PIN, LOW);
  noTone(BUZZER_PIN);
}

void loop() {
  long distanceCm = readDistanceCm();

  Serial.print("Distance (cm): ");
  Serial.println(distanceCm);

  if (distanceCm > 0 && distanceCm < ALERT_DISTANCE_CM) {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(VIBRATION_PIN, HIGH);

    // Higher-pitch tone when an obstacle is very close (< 20 cm)
    int freq = (distanceCm < URGENT_DISTANCE_CM) ? 1500 : 1000;
    tone(BUZZER_PIN, freq);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(VIBRATION_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  delay(200);
}
