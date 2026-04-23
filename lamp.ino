const int ledPin = 3;

const int trigPin = 9;
const int echoPin = 10;

int ledDistance, minDistance = 255, waitTime = 10, timerStartMillis;
float duration, distance;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
  ledDistance = (int)distance * 10;
  if(ledDistance > 255)
    ledDistance = 255;
  else if (ledDistance < 0)
    ledDistance = 0;

  if(ledDistance < minDistance)
    minDistance = ledDistance;

  
  Serial.print("Distance: ");
  Serial.println(ledDistance);
  Serial.print("min: ");
  Serial.println(minDistance);
  Serial.println();

  analogWrite(ledPin, 255 - minDistance);


  if(ledDistance > minDistance + 50 && ledDistance <= 255) { //If hand is more distant than THRESHOLD than start timer.
    Serial.println("LOCKED!");
    delay(waitTime * 1000);
    minDistance = 255;
  }
}