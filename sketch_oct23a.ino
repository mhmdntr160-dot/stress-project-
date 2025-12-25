#include <LiquidCrystal.h>

#include <Servo.h>
#include <LiquidCrystal_I2C.h>



int trig=1;
int echo=2;


int ir=3;
int led1=4;
int led2=5;
int led3=6;

int button=7;
int res;
int res1;


Servo m_door; 
Servo r_door; 
LiquidCrystal_I2C lcd(0x27, 16, 2);

float distance, time;
bool r_doorOpen=0;


int getDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  time = pulseIn(trig, HIGH);
  distance = time * (0.034 / 2);
  return distance;


void setup() {
  // put your setup code here, to run once:
 pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(ir, INPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  m_door.attach(A1);
  r_door.attach(A2);

  lcd.begin(16, 2);
  lcd.print("Smart Home Ready");
  delay(2000);
  lcd.clear();



}

void loop() {
  // put your main code here, to run repeatedly:
 int dist = getDistance();
  if (dist <= 20) {
    m_door.write(90);
    lcd.clear();
    lcd.print("Main Door Open");
    delay(2000);
    m_door.write(0);
    lcd.clear();
    lcd.print("Main Door Closed");
  }

res=digitalRead(ir);
  if (res==0) 
{
    digitalWrite(led1, HIGH);
    lcd.clear();
    lcd.print("LED 1 ON");
    delay(500);
    digitalWrite(led2, HIGH);
    lcd.clear();
    lcd.print("LED 2 ON");
    delay(500);
    digitalWrite(led3, HIGH);
    lcd.clear();
    lcd.print("LED 3 ON");
    delay(500);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
  }

res1=(digitalRead(button));
  if (res1==0 && !r_doorOpen) 
  {
    r_door.write(90);
    lcd.clear();
    lcd.print("Room Door Open");
    r_doorOpen ==1;
    delay(2000);
    r_door.write(0);
    lcd.clear();
    lcd.print("Room Door Closed");
    r_doorOpen ==0;
  }
delay(2000);
}

}
