int tempPin = A0;
int red = 11;
int yellow = 12;
int green = 13;



void setup() {
  // put your setup code here, to run once:
  pinMode(tempPin, INPUT);
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);
  Serial.begin(9600);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  int value = (analogRead(tempPin));
  Serial.println(value);
  delay(500);
  if (value < 200){ 
    digitalWrite(yellow, LOW);
    digitalWrite(green, LOW);
    while (value < 200){
    digitalWrite(red, HIGH);
    delay(300);
    digitalWrite(red, LOW);
    delay(300);
    value = analogRead(tempPin);
   }
  }
  else if (value > 200 && value < 600){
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
