#include "SR04.h"
#include "LedControl.h"
#define TRIG_PIN 12
#define ECHO_PIN 11
SR04 sr04 = SR04(ECHO_PIN,TRIG_PIN);
LedControl lc=LedControl(5,3,4,1);
long a;
unsigned long delaytime1=500;
unsigned long delaytime2=50;
int licht = B11111111;
int licht_aus = B00000000;
int abstand = 50;
int reihe = 0;


void setup() {
lc.shutdown(0,false);
lc.setIntensity(1,8);
lc.clearDisplay(0);
Serial.begin(9600);
}

void loop() {
   a=sr04.Distance();
   Serial.print(a);
   Serial.println("cm");
  delay(500);

if (a>=abstand){
  lc.setRow(0,reihe,licht);
  lc.setRow(0,1, b)
}  
  else
  lc.setRow(0,reihe,licht_aus);
  abstand=40;
  reihe=1;

}
