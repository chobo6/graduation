int TRIG04=2; 
int ECHO04=3;
int TRIG05=7; 
int ECHO05=8;
int TRIG06=11; 
int ECHO06=12;
void setup()
{
  Serial.begin(9600);
  pinMode(TRIG04,OUTPUT);
  pinMode(ECHO04,INPUT);
  pinMode(TRIG05,OUTPUT);
  pinMode(ECHO05,INPUT);
  pinMode(TRIG06,OUTPUT);
  pinMode(ECHO06,INPUT);
}

 

void loop()
{
  float duration04, cm04;
  digitalWrite(TRIG04,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG04,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG04,LOW);
  
  
  duration04 = pulseIn(ECHO04,HIGH);
  cm04 = duration04 * 340/10000/2;
  
  if(cm04 <= 8) {
  Serial.println("3on");
  }else if(cm04 > 8) {
  Serial.println("3off");
  }
  
  float duration05, cm05;
  digitalWrite(TRIG05,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG05,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG05,LOW);
  
  
  duration05 = pulseIn(ECHO05,HIGH);
  cm05 = duration05 * 340/10000/2;

 

  if(cm05 <= 8) {
  Serial.println("4on");
  }else if(cm05 > 8) {
  Serial.println("4off");
  }
  
  float duration06, cm06;
  digitalWrite(TRIG06,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG06,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG06,LOW);
  
  
  duration06 = pulseIn(ECHO06,HIGH);
  cm06 = duration06 * 340/10000/2;
  
  if(cm06 <= 8) {
  Serial.println("5on");
  }else if(cm06 > 8) {
  Serial.println("5off");
  }
  
}
