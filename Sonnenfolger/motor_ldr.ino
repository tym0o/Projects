#include <Stepper.h>

// 1. Schrittmotor einrichten (2048 Schritte = 1 Umdrehung)
const int schritteProUmdrehung = 2048;
// Pins 8, 10, 9, 11 für die ULN2003 Treiberplatine
Stepper meinMotor(schritteProUmdrehung, 8, 10, 9, 11);

// Pin für den LDR
const int ldrPin = A0;

// Schwellenwerte für die Motorsteuerung (Hysterese)
const int THRESHOLD_HIGH = 550;
const int THRESHOLD_LOW  = 450;

int aktuellerWert = 0;

void setup() {
  Serial.begin(9600);

  // Motor-Geschwindigkeit auf 10 Umdrehungen pro Minute setzen
  meinMotor.setSpeed(10);
}

// Funktion zum Auslesen des LDR-Sensors
void ldrAuslesen() {
  aktuellerWert = analogRead(ldrPin);
  Serial.print("LDR Wert: ");
  Serial.println(aktuellerWert);
}

// Funktion zur Motor-Steuerung
void motorSteuern() {
  // Wenn LDR über 550: Schritte nach rechts
  if (aktuellerWert > THRESHOLD_HIGH) {
    meinMotor.step(15); 
  } 
  // Wenn LDR unter 450: Schritte nach links
  else if (aktuellerWert < THRESHOLD_LOW) {
    meinMotor.step(-15);
  }
  // Zwischen 450 und 550 bleibt der Motor stehen
}

void loop() {
  ldrAuslesen();   // LDR messen
  motorSteuern();  // Motor bewegen
}
