#include <U8g2lib.h>
#include <Wire.h>
#include <Stepper.h>

// 1. Display einrichten (SH1106)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// 2. Schrittmotor einrichten (2048 Schritte = 1 Umdrehung)
const int schritteProUmdrehung = 2048;
// Pins 8, 10, 9, 11 für die ULN2003 Treiberplatine
Stepper meinMotor(schritteProUmdrehung, 8, 10, 9, 11);

// Pin für den LDR
int ldrPin = A0;

// Speicher für die 128 Messwerte des Graphen
int messwerte[128];
int aktuellerWert = 0;

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  // Motor-Geschwindigkeit auf 10 Umdrehungen pro Minute setzen
  meinMotor.setSpeed(10);

  // Array am Anfang leeren (alle Werte auf 0)
  int x = 0;
  while (x < 128) {
    messwerte[x] = 0;
    x = x + 1;
  }
}

// Funktion zum Auslesen des LDR-Sensors
void ldrAuslesen() {
  aktuellerWert = analogRead(ldrPin);
  Serial.println(aktuellerWert);

  // Alle alten Werte im Array nach links verschieben
  int i = 0;
  while (i < 127) {
    messwerte[i] = messwerte[i + 1];
    i = i + 1;
  }

  // Neuen Wert ganz rechts speichern und für das Display skalieren
  int yWert = map(aktuellerWert, 0, 1023, 0, 50);
  messwerte[127] = 63 - yWert;
}

// Funktion zum Zeichnen des Displays
void graphZeichnen() {
  u8g2.clearBuffer();

  // Text und aktuellen LDR-Wert anzeigen
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setCursor(0, 10);
  u8g2.print("LDR Wert: ");
  u8g2.print(aktuellerWert);

  // Drehrichtung als Text auf dem Display anzeigen
  u8g2.setCursor(0, 22);
  if (aktuellerWert > 500) {
    u8g2.print("Motor: Rechts");
  } else {
    u8g2.print("Motor: Links");
  }

  // Grundlinie zeichnen
  u8g2.drawHLine(0, 63, 128);

  // Graphen zeichnen
  int px = 0;
  while (px < 127) {
    u8g2.drawLine(px, messwerte[px], px + 1, messwerte[px + 1]);
    px = px + 1;
  }

  u8g2.sendBuffer();
}

// Funktion zur Motor-Steuerung
void motorSteuern() {
  // Wenn LDR über 500: ein kleiner Schritt nach rechts
  if (aktuellerWert > 500) {
    meinMotor.step(15); 
  } 
  // Wenn LDR unter 500: ein kleiner Schritt nach links
  else {
    meinMotor.step(-15);
  }
}

void loop() {
  ldrAuslesen();   // LDR messen
  graphZeichnen(); // Display aktualisieren
  motorSteuern();  // Motor bewegen
}