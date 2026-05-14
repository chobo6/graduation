int TRIG07=3; 
int ECHO07=2;
int TRIG08=6; 
int ECHO08=5;
int TRIG09=9; 
int ECHO09=8;
void setup()
{
  Serial.begin(9600);
  pinMode(TRIG07,OUTPUT);
  pinMode(ECHO07,INPUT);
  pinMode(TRIG08,OUTPUT);
  pinMode(ECHO08,INPUT);
  pinMode(TRIG09,OUTPUT);
  pinMode(ECHO09,INPUT);
}

 

void loop()
{
  float duration07, cm07;
  digitalWrite(TRIG07,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG07,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG07,LOW);
  
  
  duration07 = pulseIn(ECHO07,HIGH);
  cm07 = duration07 * 340/10000/2;
  
  if(cm07 <= 8) {
  Serial.println("6on");
  }else if(cm07 > 8) {
  Serial.println("6off");
  }
  
  float duration08, cm08;
  digitalWrite(TRIG08,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG08,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG08,LOW);
  
  
  duration08 = pulseIn(ECHO08,HIGH);
  cm08 = duration08 * 340/10000/2;

 

  if(cm08 <= 8) {
  Serial.println("7on");
  }else if(cm08 > 8) {
  Serial.println("7off");
  }
  
  float duration09, cm09;
  digitalWrite(TRIG09,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG09,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG09,LOW);
  
  
  duration09 = pulseIn(ECHO09,HIGH);
  cm09 = duration09 * 340/10000/2;
  
  if(cm09 <= 8) {
  Serial.println("8on");
  }else if(cm09 > 8) {
  Serial.println("8off");
  }
  
}
