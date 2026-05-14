int TRIG10=3; 
int ECHO10=2;
int TRIG11=6; 
int ECHO11=5;
int TRIG12=9; 
int ECHO12=8;
void setup()
{
  Serial.begin(9600);
  pinMode(TRIG10,OUTPUT);
  pinMode(ECHO10,INPUT);
  pinMode(TRIG11,OUTPUT);
  pinMode(ECHO11,INPUT);
  pinMode(TRIG12,OUTPUT);
  pinMode(ECHO12,INPUT);
}

 

void loop()
{
  float duration10, cm10;
  digitalWrite(TRIG10,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG10,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG10,LOW);
  
  
  duration10 = pulseIn(ECHO10,HIGH);
  cm10 = duration10 * 340/10000/2;
  
  if(cm10 <= 8) {
  Serial.println("9on");
  }else if(cm10 > 8) {
  Serial.println("9off");
  }
  
  float duration11, cm11;
  digitalWrite(TRIG11,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG11,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG11,LOW);
  
  
  duration11 = pulseIn(ECHO11,HIGH);
  cm11 = duration11 * 340/10000/2;

 

  if(cm11 <= 8) {
  Serial.println("0don");
  }else if(cm11 > 8) {
  Serial.println("0doff");
  }
  
  float duration12, cm12;
  digitalWrite(TRIG12,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG12,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG12,LOW);
  
  
  duration12 = pulseIn(ECHO12,HIGH);
  cm12 = duration12 * 340/10000/2;
  
  if(cm12 <= 8) {
  Serial.println("1don");
  }else if(cm12 > 8) {
  Serial.println("1doff");
  }
  
}
