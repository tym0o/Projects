#include <U8g2lib.h>
#include <Wire.h>
#include <Stepper.h>

// 1. Display einrichten (SH1106 mit Page Buffer _1_)
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// 2. Schrittmotor einrichten (2048 Schritte = 1 Umdrehung)
const int schritteProUmdrehung = 2048;
Stepper meinMotor(schritteProUmdrehung, 8, 10, 9, 11);

// Pins für die 4 LDRs (A0 bis A3)
const int ldrPins[4] = {A0, A1, A2, A3};
int ldrWerte[4];
int gerundet1 = 0;
int gerundet2 = 0;

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  // Motor-Geschwindigkeit auf 15 RPM
  meinMotor.setSpeed(15);
}

// Funktion zum Auslesen und Runden
void ldrAuslesen() {
  for (int i = 0; i < 4; i++) {
    ldrWerte[i] = analogRead(ldrPins[i]);
  }
  
  // Werte auf 20er-Schritte runden
  gerundet1 = (ldrWerte[0] + 10) / 20 * 20;
  gerundet2 = (ldrWerte[1] + 10) / 20 * 20;
}

// Funktion zum Zeichnen auf dem Display
void displayAktualisieren() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tf);
    
    u8g2.setCursor(0, 10);
    u8g2.print("LDR 1: "); u8g2.print(ldrWerte[0]); 
    u8g2.print(" ("); u8g2.print(gerundet1); u8g2.print(")");

    u8g2.setCursor(0, 22);
    u8g2.print("LDR 2: "); u8g2.print(ldrWerte[1]); 
    u8g2.print(" ("); u8g2.print(gerundet2); u8g2.print(")");

    u8g2.setCursor(0, 34);
    u8g2.print("LDR 3: "); u8g2.print(ldrWerte[2]);

    u8g2.setCursor(0, 46);
    u8g2.print("LDR 4: "); u8g2.print(ldrWerte[3]);

    // Status mit Toleranz von 60 auf dem Display anzeigen
    u8g2.setCursor(0, 60);
    if (abs(gerundet1 - gerundet2) <= 60) {
      u8g2.print("Motor: Stopp (Toleranz)");
    } else if (gerundet1 > gerundet2) {
      u8g2.print("Motor: Rechts");
    } else {
      u8g2.print("Motor: Links");
    }
    
  } while (u8g2.nextPage());
}

// Funktion zur Motor-Steuerung mit Toleranzbereich von 60
void motorSteuern() {
  if (abs(gerundet1 - gerundet2) <= 60) {
    // Differenz ist kleiner oder gleich 60 -> Motor bleibt stehen
  } 
  else if (gerundet1 > gerundet2) {
    meinMotor.step(40); 
  } 
  else {
    meinMotor.step(-40);
  }
}

void loop() {
  ldrAuslesen();         
  displayAktualisieren();
  motorSteuern();        
}