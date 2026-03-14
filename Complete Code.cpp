#include <PWM.h>
#include <Servo.h>
int revRight = A7;
int revLeft = A6;
int gridLd=A4;
int gridLu=A5;
int gridR=A3;
int M1A=9;
int M1B=8;
int PWM1=A0;
int M2A=12;
int M2B=11;
int PWM2=A1;
int frntleft=2;
int frntright=A2;
int frntleftleft=3;
int frntrightright=6;
int treesensor = 10;
int Junction = 0;
bool booler = 1;
int pos=0;
bool dontpick = 0;
int speed1 = 0;
int speed2 = 0;
int S1, S2, S3;
//int32_t frequency = 25;
int reversing = 1;
Servo myservo;  
void setup() {
  Serial.begin(9600);
  Junction = 0;
  //InitTimersSafe();
  //myservo.attach(5); 

  pinMode(M1A, OUTPUT);
  pinMode(M1B, OUTPUT);
  pinMode(PWM1, OUTPUT);
  pinMode(M2A, OUTPUT);
  pinMode(M2B, OUTPUT);
  pinMode(PWM2, OUTPUT);
  pinMode(frntleft, INPUT);
  pinMode(frntright, INPUT);
  pinMode(frntleftleft, INPUT);
  pinMode(frntrightright, INPUT);
  pinMode(revLeft, INPUT);
  pinMode(revRight, INPUT);
  pinMode(gridLu, INPUT);
  pinMode(gridR, INPUT);
  pinMode(gridLd, INPUT);
  //pinMode(rightSensor, INPUT);
  pinMode(treesensor, INPUT);
myservo.attach(5);  
myservo.write(0);
}

void Movefrwd(){
 digitalWrite(M1A, 0);
 digitalWrite(M1B, 1);
 analogWrite(PWM1, speed1);
digitalWrite(M2A, 0);
 digitalWrite(M2B, 1);
 analogWrite(PWM2, speed1);
 
}

void Moveback(){
  digitalWrite(M1A, 1);
 digitalWrite(M1B, 0);
 analogWrite(PWM1, speed1);
digitalWrite(M2A, 1);
 digitalWrite(M2B, 0);
 analogWrite(PWM2, speed1);
}

void Moveright(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 1);
  analogWrite(PWM1, speed1);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 0);
  analogWrite(PWM2, 0);
}

void RevMoveright(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 0);
  analogWrite(PWM1, speed1);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 1);
  analogWrite(PWM2, 0);
}

void Moveleft(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 0);
  analogWrite(PWM1, 0);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 1);
  analogWrite(PWM2, speed1);
}
void RevMoveleft(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 1);
  analogWrite(PWM1, 0);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 0);
  analogWrite(PWM2, speed1);
}


void RotateRight(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 1);
  analogWrite(PWM1, 200);
  digitalWrite(M2A, 1);
  digitalWrite(M2B, 0);
  analogWrite(PWM2, 200);
}

void RotateLeft(){
  digitalWrite(M1A, 1);
  digitalWrite(M1B, 0);
  analogWrite(PWM1, 200);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 1);
  analogWrite(PWM2, 200);
}
void stop(){
  digitalWrite(M1A, 0);
  digitalWrite(M1B, 0);
  analogWrite(PWM1, 0);
  digitalWrite(M2A, 0);
  digitalWrite(M2B, 0);
  analogWrite(PWM2, 0);
}

void RevLine(){
int LeftBack = digitalRead(revLeft);
int RightBack = digitalRead(revRight);

if(LeftBack == 1 && RightBack == 1){
  Moveback();
} else if(LeftBack == 0){
  RevMoveleft();
} else if(RightBack == 0){
  RevMoveright();
}

}




void liner(){
  while(1){
  int tree = digitalRead(treesensor);
  int frnt1left = digitalRead(frntleft) || digitalRead(frntleftleft);
  int frnt1right = digitalRead(frntright) || digitalRead(frntrightright);
  //int rightValue = digitalRead(rightSensor);

  
  if(frnt1left == 0 && frnt1right == 0){
  stop();
  }
  else if(frnt1left == 1 && frnt1right == 1){
  return;
  }
  else if(frnt1right == 0){
  Moveleft();
  } 
  else if(frnt1left == 0){
  Moveright();
  }
  }
  }

void serveopen(){
  myservo.attach(5);  
 myservo.write(0);
}


void serveclose(){
  myservo.attach(5);  
 myservo.write(120);
}
void loop() {

 speed1 = 130;
 speed2 = 130;


int tree = digitalRead(treesensor);
int frnt1left = digitalRead(frntleft) || digitalRead(frntleftleft);
  int frnt1right = digitalRead(frntright) || digitalRead(frntrightright);
  //int rightValue = digitalRead(rightSensor);
  int leftValue = digitalRead(frntleftleft);
  int rightValue = digitalRead(frntrightright);

  // Serial.print(frnt1left);
  // Serial.print(frnt1right);
  // Serial.print("||||");
  
  if(frnt1left == 0 && frnt1right == 0){
  stop();
  }
  else if(frnt1left == 1 && frnt1right == 1){
  Movefrwd();}
  else if(frnt1right == 0){
  Moveleft();
  } 
  else if(frnt1left == 0){
  Moveright();
  }
  
// junction code 
if (leftValue == 1 && rightValue == 1) {
  delay(300);

  Junction++;
  frnt1left = digitalRead(frntleft);
  frnt1right = digitalRead(frntright);
  //rightValue = digitalRead(rightSensor);
  leftValue = digitalRead(frntleftleft);
  rightValue = digitalRead(frntrightright);
  Serial.print(Junction);
  Serial.println(" ");
}

if(dontpick==0){
 if(digitalRead(treesensor)==0){

 stop();
 myservo.attach(5);  
 myservo.write(175);

stop();
delay(1000);
 Movefrwd(); 
 dontpick=1;
  
   }
}


if (Junction==2)
{
  RotateLeft(); //left is right
       delay(300);
          frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(70);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  stop();
  delay(300);
  unsigned long previousmillis = millis();
      while (millis() - previousmillis < 700){
        int frnt1left = digitalRead(frntleft) || digitalRead(frntleftleft);
  int frnt1right = digitalRead(frntright) || digitalRead(frntrightright);
  //int rightValue = digitalRead(rightSensor);
  int leftValue = digitalRead(frntleftleft);
  int rightValue = digitalRead(frntrightright);

  // Serial.print(frnt1left);
  // Serial.print(frnt1right);
  // Serial.print("||||");
  
  if(frnt1left == 0 && frnt1right == 0){
  stop();
  }
  else if(frnt1left == 1 && frnt1right == 1){
  Movefrwd();}
  else if(frnt1right == 0){
  Moveleft();
  } 
  else if(frnt1left == 0){
  Moveright();
  }
        
      }
  stop();
  delay(500);
   //READER CODE 
  S1 = digitalRead(gridLu);
  S2 = digitalRead(gridR);
  S3 = digitalRead(gridLd);
  Moveback();
  delay(500);
  Junction++;
  Junction++;
  Junction++;
  liner();
 

  RotateRight(); //left is right
       delay(300);
          frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateRight();
    delay(50);
    stop();
    delay(70);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
}
  


if(S1 == 1 && S2 == 1 && S3 == 0){
//L5-------------------------------------------------------------------------------

if (Junction == 7 || Junction == 14 || Junction == 16 || Junction == 19  || Junction == 21 || Junction == 25 || Junction == 36|| Junction == 38 || Junction == 41 || Junction == 44|| Junction == 47|| Junction == 49|| Junction == 53|| Junction == 72|| Junction == 75|| Junction == 84|| Junction == 98|| Junction == 100|| Junction == 106 ) {
   
       RotateLeft(); //left is right
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
liner();
    
  }
  if (Junction == 27 || Junction == 55 || Junction == 64 || Junction ==67|| Junction == 69 || Junction == 77|| Junction == 86|| Junction == 104|| Junction == 109) {
       RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
   RotateRight();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
  liner();

  } 

  if (Junction == 30||Junction == 58 || Junction == 80|| Junction == 91 || Junction == 95) {
  stop();
  delay(200);
        RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
  RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
   stop();
  delay(100);
  liner();
       Junction++;
 

  }

  if (Junction ==24 || Junction == 35 || Junction == 52 || Junction == 63 || Junction == 74 || Junction == 83|| Junction == 94|| Junction == 103 )
  { 
    liner(); //uppdar
    Movefrwd();
      delay(600);
      stop();
      delay(300);
    myservo.attach(5);
    myservo.write(0);
    delay(200);
    Moveback();
    delay(510); //DROP NUMBER 
    stop();
    delay(500);
    stop();
   delay(100);
  dontpick = 0;
  Junction++;
  }
 if  (Junction == 111)
 {
  stop();
  delay(2300);
 }
 //l5------------------------------------------------------------------------------------------
  } else if (S1 == 0 && S2 == 0 && S3 == 0){
    //L2 --------------------------------------------------------------------------------
    if (Junction == 7 || Junction == 10 ||Junction == 21||Junction == 25||Junction == 30 ||Junction == 41||Junction == 44||Junction == 58|| Junction == 63||Junction == 65||Junction == 68||Junction == 74 || Junction == 87||Junction == 90||Junction == 94||Junction == 98||Junction == 101) {
       RotateLeft(); //left is right
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
liner();
    
  }
  if ( Junction == 14 ||  Junction == 33 || Junction == 39  || Junction == 48 || Junction == 51 || Junction == 53|| Junction == 60|| Junction ==71||Junction ==81||Junction == 84||Junction ==103  ) {
       RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
   RotateRight();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
  liner();

  } 

  if (Junction == 18 ||Junction == 36 || Junction == 77) {
  stop();
  delay(200);
        RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
  RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
   stop();
  delay(100);
  liner();
       Junction++;
 

  }

  if (Junction ==29 || Junction == 43 || Junction == 47 || Junction == 57 || Junction == 73 || Junction == 83 || Junction == 100 )
  { 
    liner(); //uppdar
    Movefrwd();
      delay(600);
      stop();
      delay(300);
    myservo.attach(5);
    myservo.write(0);
    delay(200);
    Moveback();
    delay(510); //DROP NUMBER 
    stop();
    delay(500);
    stop();
   delay(100);
  dontpick = 0;
  Junction++;
  }
 if  (Junction == 108)
 {
  stop();
  delay(2500);
 }
 //L2-----------------------------------------------------------------------------------------
  } else if (S1 == 0 && S2 == 0 && S3 == 1){
    //L1 ------------------------------------------------------------------------------------------------------------
    if (Junction == 7 || Junction == 10 ||Junction == 18 ||Junction == 21 ||Junction == 35||Junction == 38|| Junction == 40||Junction == 45||Junction == 48||Junction == 60 || Junction == 63 ||Junction == 71 ||Junction == 74 || Junction == 79 || Junction == 81 || Junction == 85 || Junction == 88 ) {
       RotateLeft(); //left is right
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
liner();
    
  }
  if ( Junction == 12 || Junction == 16 || Junction == 23 || Junction == 31  || Junction == 43 || Junction == 50 || Junction == 68|| Junction == 76 || Junction == 90 ) {
       RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
   RotateRight();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
  liner();

  } 

  if (Junction == 26 || Junction == 53|| Junction == 58 || Junction == 66) {
  stop();
  delay(200);
        RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
  RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
   stop();
  delay(100);
  liner();
       Junction++;
 

  }

  if (Junction ==20 || Junction == 30 || Junction == 34 || Junction == 47 || Junction == 57 || Junction == 73 || Junction == 87 )
  { 
    liner(); //uppdar
    Movefrwd();
      delay(600);
      stop();
      delay(300);
    myservo.attach(5);
    myservo.write(0);
    delay(200);
    Moveback();
    delay(510); //DROP NUMBER 
    stop();
    delay(500);
    stop();
   delay(100);
  dontpick = 0;
  Junction++;
  }
//L2-------------------------------------------------
  } else if (S1 == 1 && S2 == 0 && S3 == 0){
    //L4 ----------------------------------------------------------------------------
    if (Junction == 7 || Junction == 10 ||Junction == 19||Junction == 23||Junction == 31 ||Junction == 34||Junction == 36||Junction == 39||Junction == 47|| Junction == 49|| Junction == 54|| Junction == 62|| Junction == 65) {
       RotateLeft(); //left is right
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
liner();
    
  }
  if ( Junction == 13 ||  Junction == 16 || Junction == 25 || Junction == 29 || Junction == 41 || Junction == 45|| Junction == 60|| Junction == 67|| Junction == 77  ) {
       RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
   RotateRight();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
  liner();

  } 

  if (Junction == 27 ||Junction == 43 || Junction == 52||Junction == 57||Junction == 69|| Junction == 74) {
  stop();
  delay(200);
        RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
  RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
   stop();
  delay(100);
  liner();
       Junction++;
 

  }

  if (Junction ==22 || Junction == 33 || Junction == 38 || Junction == 51 || Junction == 64 || Junction ==  73)
  { 
    liner(); //uppdar
    Movefrwd();
      delay(600);
      stop();
      delay(300);
    myservo.attach(5);
    myservo.write(0);
    delay(200);
    Moveback();
    delay(510); //DROP NUMBER 
    stop();
    delay(500);
    stop();
   delay(100);
  dontpick = 0;
  Junction++;
  }
 if  (Junction == 82)
 {
  stop();
  delay(2500);
 }
 //L4 ----------------------------------------------------------------------------
  } else if(S1 == 0 && S2 == 1 && S3 == 0){
    //L3 --------------------------------------------------------------------------
    if (Junction == 7 || Junction == 10 ||Junction == 18||Junction == 21||Junction == 34 ||Junction == 38||Junction == 50||Junction == 53||Junction == 60) {
       RotateLeft(); //left is right
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
    RotateLeft();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
liner();
    
  }
  if ( Junction == 12 ||  Junction == 16 || Junction == 23 || Junction == 30 || Junction == 40 || Junction == 46|| Junction == 55) {
       RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft); // Update frnt1left inside the loop
   frnt1right = digitalRead(frntright);
   RotateRight();
    delay(50);
    stop();
    delay(50);
       }
  while (!(frnt1left == 1 && frnt1right == 1));
  Junction++;
  liner();

  } 

  if (Junction == 25 ||Junction == 32 || Junction == 42||Junction == 48||Junction == 57) {
  stop();
  delay(200);
        RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
  RotateRight();
       delay(400);
       do {
   frnt1left = digitalRead(frntleft);
   frnt1right = digitalRead(frntright); // Update frnt1left inside the loop
    RotateRight();
    delay(50);
    stop();
    delay(50);
  }while (!(frnt1left == 1 && frnt1right == 1));
   stop();
  delay(100);
  liner();
       Junction++;
 

  }

  if (Junction ==20 || Junction == 29 || Junction == 37 || Junction == 45 || Junction == 52 || Junction ==  59)
  { 
    liner(); //uppdar
    Movefrwd();
      delay(600);
      stop();
      delay(300);
    myservo.attach(5);
    myservo.write(0);
    delay(200);
    Moveback();
    delay(510); //DROP NUMBER 
    stop();
    delay(500);
    stop();
   delay(100);
  dontpick = 0;
  Junction++;
  }
 if  (Junction == 65)
 {
  stop();
  delay(5000);
 }
 //L3-------------------------------------------------------------------------
  }
  

}

