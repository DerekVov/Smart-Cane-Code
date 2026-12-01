#define TRIG_PIN 1
#define ECHO_PIN 2
#define TRIG_PIN 3
#define ECHO_PIN 4
#define TRIG_PIN 5
#define ECHO_PIN 6

const int echoLeft = 2; // left echo sensor
const int trigLeft = 3; // left trig sensor
const int echoRight = 4; // right echo sensor
const int trigRight = 5; // right trig sensor
const int echoCenter = 6; // center echo sensor
const int trigCenter = 7;// center trig sensor
//test

//Vibrtation motor
const int motorPin(9);

float distance(int echoPin, int trigPin) // returns distance in centimeters
{
  long duration;
  float distance;
  
  pinMode(trigPin, OUTPUT);
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(trigPin, LOW);

  pinMode(echoPin, INPUT);
  duration = pulseIn(echoPin, HIGH);
  distance = duration / 29 / 2;
  
  return distance;
}

//Alert Functions
void alertObstacle(float distance){
  if(distance <= 15){
    analogWrite(motorPin, 255); // Full speed
  }
  else if(distance <= 30){
    analogWrite(motorPin, 180); // Medium speed
  }
  else if(distance <= 50){
    analogWrite(motorPin, 100); // Slow speed
  }
  else{
    analogWrite(motorPin, 0); // Off
  }
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);

  pinMode(trigCenter, OUTPUT);
  pinMode(echoCenter, INPUT);

  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  pinMode(motorPin, OUTPUT);

}

void loop() {
  float leftDistance = distance(trigLeft, echoLeft);
  float centerDistance = distance(trigCenter, echoCenter);
  float rightDistance = distance(trigRight, echoRight);

  float closestDistance = leftDistance;
  String obstacleLocation = "Left";

  if (centerDistance < closestDistance){
    closestDistance = centerDistance;
    obstacleLocation = "Center";
  }

  if (rightDistance < closestDistance){
    closestDistance = rightDistance;
    obstacleLocation = "Right";
  }

  // Motor Alert
  alertObstacle(closestDistance);

  // Display Information for Testing
  Serial.print("Left: ");
  Serial.print(leftDistance);
  Serial.print(" cm  ");

  Serial.print("Center: ");
  Serial.print(centerDistance);
  Serial.print(" cm  ");

  Serial.print("Right: ");
  Serial.print(rightDistance);
  Serial.print(" cm  ");

  Serial.print("Closest: ");
  Serial.print(closestDistance);
  Serial.print(" cm  ");

  Serial.print("Obstacle Location: ");
  Serial.println(obstacleLocation);

  delay(100);
}
