#include <U8g2lib.h>
#include <Wire.h>
#include <Stepper.h>

// 1. Display einrichten (SH1106 mit Page Buffer _1_ zur RAM-Schonung)
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// 2. Schrittmotor einrichten (2048 Schritte = 1 Umdrehung)
const int schritteProUmdrehung = 2048;
// Pins 8, 10, 9, 11 für die ULN2003 Treiberplatine
Stepper meinMotor(schritteProUmdrehung, 8, 10, 9, 11);

// Pins für die 4 LDRs (A0 bis A3)
const int ldrPins[4] = {A0, A1, A2, A3};
int ldrWerte[4];
int durchschnitt = 0;

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  // Motor-Geschwindigkeit auf 10 Umdrehungen pro Minute setzen
  meinMotor.setSpeed(10);
}

// Funktion zum Auslesen aller 4 LDR-Sensoren
void ldrAuslesen() {
  int summe = 0;
  for (int i = 0; i < 4; i++) {
    ldrWerte[i] = analogRead(ldrPins[i]);
    summe += ldrWerte[i];
  }
  // Durchschnitt berechnen für die Motorsteuerung
  durchschnitt = summe / 4;
}

// Funktion zum Zeichnen der 4 Werte auf dem Display
void displayAktualisieren() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tf);
    
    // LDR 1 anzeigen
    u8g2.setCursor(0, 10);
    u8g2.print("LDR 1: ");
    u8g2.print(ldrWerte[0]);

    // LDR 2 anzeigen
    u8g2.setCursor(0, 22);
    u8g2.print("LDR 2: ");
    u8g2.print(ldrWerte[1]);

    // LDR 3 anzeigen
    u8g2.setCursor(0, 34);
    u8g2.print("LDR 3: ");
    u8g2.print(ldrWerte[2]);

    // LDR 4 anzeigen
    u8g2.setCursor(0, 46);
    u8g2.print("LDR 4: ");
    u8g2.print(ldrWerte[3]);

    // Motor-Richtung basierend auf dem Durchschnitt anzeigen
    u8g2.setCursor(0, 60);
    if (durchschnitt > 500) {
      u8g2.print("Motor: Rechts");
    } else {
      u8g2.print("Motor: Links");
    }
    
  } while (u8g2.nextPage());
}

// Funktion zur Motor-Steuerung (nutzt den Durchschnitt)
void motorSteuern() {
  if (durchschnitt > 500) {
    meinMotor.step(30); 
  } else {
    meinMotor.step(-30);
  }
}

void loop() {
  ldrAuslesen();         // Alle 4 LDRs messen
  displayAktualisieren();// Werte auf Display bringen
  motorSteuern();        // Motor bewegen
}