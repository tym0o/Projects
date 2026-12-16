#include <Wire.h>                   //Die Bibiolothek "Wire.h" wird in das Projekt eingebunden
#include <LiquidCrystal_I2C.h>      //Die Bibiolothek "LiquidCrystal_I2C.h" wird in das Projekt eingebunden
LiquidCrystal_I2C Lcd (0x27,17,2);  //Die Art und Größe des Displays wird festgelegt
int i;                              //Die ganzzahlige Variable "i" wird erstellt.
int LED = 9;                        //Das Wort "LED" steht jetzt für den Wert 9
int eingang = A0;                   //"eingang" steht jetzt für den Analogen Pin 0
int m1, m2, m3, m4, m5, m6, m7, m8, m9, m10; //Die Variablen für die Messwerte werden definiert
int vordurchschnitt, durchschnitt;  //Die Variablen für den Durchschnitt werden definiert
void setup() {
pinMode(2,OUTPUT);
  pinMode(4, INPUT_PULLUP);         //Pin 4 wird als Taster festgelegt
  Lcd.init();                       //Das Display wird gestartet
pinMode(LED, OUTPUT);               //"LED" wird als Output festgelegt
Serial.begin(9600);                 //Der serielle Monitor wird gestartet
presentby();                        //Das Unterprogramm "presentby" wird ausgeführt
}

void loop() {

i=digitalRead(4);                   //Der momentane Zustand des Tasters wird abgefragt und in der Variable "i" gespeichert
 if(i==0){
  start();                          //Das Unterprogramm "start" wird ausgeführt
 }
}

void start() {
 digitalWrite(2,HIGH);
digitalWrite(LED,HIGH);             //"LED" wird angeschaltet
Lcd.clear();                        //Die Anzeige des LCD Displays wird gelöscht
Lcd.setCursor(0,0);                 //Der Cursor wird in Spalte 0 und Zeile 0 gesetzt                                                  //autoscroll()?
Lcd.print("Es wird gemessen!");     //
Lcd.setCursor(0,1);                 //Der Cursor wird in Spalte 0 und Zeile 1 gesetzt
Lcd.print("Messwert 1/10....");
m1 =analogRead(eingang);            //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m1" abgespeichert
Serial.print("Messwert 1: ");
Serial.println(m1);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 2/10....");
m2 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m2" abgespeichert
Serial.print("Messwert 2: ");
Serial.println(m2);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 3/10....");
m3 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m3" abgespeichert
Serial.print("Messwert 3: ");
Serial.println(m3);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 4/10....");
m4 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m4" abgespeichert
Serial.print("Messwert 4: ");
Serial.println(m4);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 5/10....");
m5 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m5" abgespeichert
Serial.print("Messwert 5: ");
Serial.println(m5);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 6/10....");
m6 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m6" abgespeichert
Serial.print("Messwert 6: ");
Serial.println(m6);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 7/10....");
m7 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m7" abgespeichert
Serial.print("Messwert 7: ");
Serial.println(m7);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 8/10....");
m8 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m8" abgespeichert
Serial.print("Messwert 8: ");
Serial.println(m8);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 9/10....");
m9 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m9" abgespeichert
Serial.print("Messwert 9: ");
Serial.println(m9);
delay(1000);

Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Es wird gemessen!");
Lcd.setCursor(0,1);
Lcd.print("Messwert 10/10....");
m10 =analogRead(eingang); //Die Spannung an dem Fotowiderstand wird ausgelesen und unter der Variable "m10" abgespeichert
Serial.print("Messwert 10: ");
Serial.println(m10);
delay(1000);

digitalWrite(LED,LOW);
vordurchschnitt=m1+m2+m3+m4+m5+m6+m7+m8+m9+m10;
durchschnitt= vordurchschnitt/10;
Lcd.clear();
Lcd.setCursor(0,0);
Lcd.print("Gemessener Wert:");
Lcd.setCursor(6,1);
Lcd.print(durchschnitt);
Serial.print("Durchscnittswert: ");
Serial.println(durchschnitt);  

  
  }

  void presentby() {

Lcd.clear();
Lcd.setCursor(4,0);
Lcd.print("Code by");
Lcd.setCursor(5,1);
Lcd.print("Felix");
delay(1000);
Lcd.clear();
Lcd.setCursor(4,0);
Lcd.print("Code by");
Lcd.setCursor(5,1);
Lcd.print("Timo");
delay(1000); 
Lcd.clear();
Lcd.setCursor(4,0);
Lcd.print("Code by");
Lcd.setCursor(5,1);
Lcd.print("Thilo");
delay(1000);
Lcd.clear();
  }
