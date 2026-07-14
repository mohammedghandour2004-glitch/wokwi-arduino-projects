
int echo = 9;
int trig = 10;
long duration;
int distance;
int red = 11;
int yellow = 12;
int green = 13;

void setup() {
  // put your setup code here, to run once:
pinMode(echo, INPUT);
pinMode(trig, OUTPUT);
pinMode(red, OUTPUT);
pinMode(yellow, OUTPUT);
pinMode(green, OUTPUT);
Serial.begin(9600);
}

void loop() {

  // put your main code here, to run repeatedly:

digitalWrite(trig, LOW);
delayMicroseconds(10);
digitalWrite(trig, HIGH);
delayMicroseconds(10);
digitalWrite(trig, LOW);

 duration = pulseIn(echo, HIGH);
 distance = duration * 0.034 / 2;
 
 Serial.print("Distance");
 Serial.println(distance);

 if (distance <= 100){
  digitalWrite(red, HIGH);
  digitalWrite(yellow, LOW);
  digitalWrite(green, LOW);
 }
 else if (distance > 100 && distance < 300){
    digitalWrite(red, LOW);
  digitalWrite(yellow, HIGH);
  digitalWrite(green, LOW);
 }
 else {
  digitalWrite(red, LOW);
  digitalWrite(yellow, LOW);
  digitalWrite(green, HIGH);
 }


}

