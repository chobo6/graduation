int TRIG01=2; 
int ECHO01=3;
int TRIG02=7; 
int ECHO02=8;
int TRIG03=11; 
int ECHO03=12;
void setup()
{
  Serial.begin(9600);
  pinMode(TRIG01,OUTPUT);
  pinMode(ECHO01,INPUT);
  pinMode(TRIG02,OUTPUT);
  pinMode(ECHO02,INPUT);
  pinMode(TRIG03,OUTPUT);
  pinMode(ECHO03,INPUT);
}

 

void loop()
{
  float duration01, cm01;
  digitalWrite(TRIG01,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG01,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG01,LOW);
  
  
  duration01 = pulseIn(ECHO01,HIGH);
  cm01 = duration01 * 340/10000/2;
  
  if(cm01 <= 8) {
  Serial.println("0on");
  }else if(cm01 > 8) {
  Serial.println("0off");
  }
  
  float duration02, cm02;
  digitalWrite(TRIG02,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG02,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG02,LOW);
  
  
  duration02 = pulseIn(ECHO02,HIGH);
  cm02 = duration02 * 340/10000/2;

 

  if(cm02 <= 8) {
  Serial.println("1on");
  }else if(cm02 > 8) {
  Serial.println("1off");
  }
  
  float duration03, cm03;
  digitalWrite(TRIG03,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG03,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG03,LOW);
  
  
  duration03 = pulseIn(ECHO03,HIGH);
  cm03 = duration03 * 340/10000/2;
  
  if(cm03 <= 8) {
  Serial.println("2on");
  }else if(cm03 > 8) {
  Serial.println("2off");
  }
  delay(500);
}
