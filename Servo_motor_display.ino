#include <U8g2lib.h>
#include <Wire.h>
#include <Stepper.h>
#include <Servo.h>

// Pager-Buffer ('1') spart Speicher auf dem Arduino
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

Stepper meinMotor(2048, 8, 10, 9, 11);
Servo meinServo;

// LDR Pins
int ldrA0 = A0;
int ldrA1 = A1;
int ldrA2 = A2;
int ldrA3 = A3;

int servoPin = 3;
int servoWinkel = 90; // Startposition in der Mitte (0-180 Grad)

const int toleranz = 20; // Erlaubte Abweichung zwischen zwei LDRs

// Messwerte (auf gerundete Zahlen)
int wertA0 = 0;
int wertA1 = 0;
int wertA2 = 0;
int wertA3 = 0;

byte messwerte[128]; // Graph für das Display

// Hilfsfunktion zum Runden auf 10er-Schritte (z. B. 543 -> 540)
int runden(int wert) {
  return ((wert + 10) / 20) * 20;
}

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  meinMotor.setSpeed(10);
  meinServo.attach(servoPin);
  meinServo.write(servoWinkel);

  for (int i = 0; i < 128; i++) {
    messwerte[i] = 0;
  }
}

void ldrAuslesen() {
  // LDRs einlesen und die Werte runden
  wertA0 = runden(analogRead(ldrA0));
  wertA1 = runden(analogRead(ldrA1)+100);
  wertA2 = runden(analogRead(ldrA2));
  wertA3 = runden(analogRead(ldrA3));

  // Mittelwert für die Anzeige im Graphen berechnen
  int mittelwert = (wertA0 + wertA1 + wertA2 + wertA3) / 4;

  for (int i = 0; i < 127; i++) {
    messwerte[i] = messwerte[i + 1];
  }

  int hoehe = map(mittelwert, 400, 1023, 0, 50);
  messwerte[127] = 63 - hoehe;
}

void graphZeichnen() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tf);
    
    // Werte anzeigen
    u8g2.setCursor(0, 10);
    u8g2.print(F("M:"));
    u8g2.print(wertA0);
    u8g2.print(F("/"));
    u8g2.print(wertA1);

    u8g2.setCursor(64, 10);
    u8g2.print(F("S:"));
    u8g2.print(wertA2);
    u8g2.print(F("/"));
    u8g2.print(wertA3);

    u8g2.drawHLine(0, 63, 128);

    for (int i = 0; i < 127; i++) {
      u8g2.drawLine(i, messwerte[i], i + 1, messwerte[i + 1]);
    }
  } while (u8g2.nextPage());
}

void motorenSteuern() {
  // --- 1. SCHRITTMOTOR (A0 vs A1) ---
  int diffMotor = wertA0 - wertA1;

  // Wenn der Unterschied größer als die Toleranz ist (abs() ignoriert Vorzeichen)
  if (abs(diffMotor) > toleranz) {
    if (wertA0 > wertA1) {
      meinMotor.step(15);  // Dreht nach rechts
    } else {
      meinMotor.step(-15); // Dreht nach links
    }
  }

  // --- 2. SERVO (A2 vs A3) ---
  int diffServo = wertA2 - wertA3;

  if (abs(diffServo) > toleranz) {
    if (wertA2 > wertA3) {
      servoWinkel += 2; // Schrittweise nach rechts drehen
    } else {
      servoWinkel -= 2; // Schrittweise nach links drehen
    }

    // Begrenzung, damit der Servo nicht über 0° oder 180° dreht
    servoWinkel = constrain(servoWinkel, 0, 180);
    meinServo.write(servoWinkel);
  }
}

void loop() {
  ldrAuslesen();
  graphZeichnen();
  motorenSteuern();
}