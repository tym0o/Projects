#include <U8g2lib.h>
#include <Wire.h>
#include <Stepper.h>
#include <Servo.h>

// Pager-Buffer ('1') spart Speicher auf dem Arduino
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Motoren definieren
Stepper meinMotor(2048, 8, 10, 9, 11);
Servo meinServo1;
Servo meinServo2;

// LDR Pins (Eck-Anordnung)
// A0 = Oben-Links, A1 = Oben-Rechts, A2 = Unten-Links, A3 = Unten-Rechts
int ldrA0 = A0;
int ldrA1 = A1;
int ldrA2 = A2;
int ldrA3 = A3;

int servoPin1 = 3;
int servoPin2 = 4;
int servoWinkel = 90; // Startposition in der Mitte (0-180 Grad)

const int toleranz = 20; // Erlaubte Abweichung

// Messwerte
int wertA0 = 0;
int wertA1 = 0;
int wertA2 = 0;
int wertA3 = 0;

byte messwerte[128]; // Graph für das Display

// Hilfsfunktion zum Runden auf 20er-Schritte
int runden(int wert) {
  return ((wert + 10) / 20) * 20;
}

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  meinMotor.setSpeed(10);
  
  // Beide Servos initialisieren
  meinServo1.attach(servoPin1);
  meinServo2.attach(servoPin2);
  
  // Startpositionen setzen (Servo 2 läuft spiegelverkehrt)
  meinServo1.write(servoWinkel);
  meinServo2.write(180 - servoWinkel);

  for (int i = 0; i < 128; i++) {
    messwerte[i] = 0;
  }
}

void ldrAuslesen() {
  // LDRs einlesen und die Werte runden
  wertA0 = runden(analogRead(ldrA0));
  wertA1 = runden(analogRead(ldrA1));
  wertA2 = runden(analogRead(ldrA2));
  wertA3 = runden(analogRead(ldrA3));

  // Mittelwert für die Anzeige im Graphen berechnen
  int mittelwert = (wertA0 + wertA1 + wertA2 + wertA3) / 4;

  for (int i = 0; i < 127; i++) {
    messwerte[i] = messwerte[i + 1];
  }

  int hoehe = map(mittelwert, 400, 1023, 0, 50);
  messwerte[127] = 63 - constrain(hoehe, 0, 63);

  // --- SERIELLER MONITOR AUSGABE ---
  Serial.print("A0(OL): "); Serial.print(wertA0);
  Serial.print("\tA1(OR): "); Serial.print(wertA1);
  Serial.print("\tA2(UL): "); Serial.print(wertA2);
  Serial.print("\tA3(UR): "); Serial.print(wertA3);
  Serial.print("\tMittelwert: "); Serial.println(mittelwert);
}

void graphZeichnen() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tf);
    
    // Werte oben auf dem Display anzeigen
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
  // --- 1. SCHRITTMOTOR (Links vs. Rechts) ---
  // Summe linke Ecken (A0 + A2) gegen Summe rechte Ecken (A1 + A3)
  int linkeSeite = wertA0 + wertA2;
  int rechteSeite = wertA1 + wertA3;
  int diffMotor = linkeSeite - rechteSeite;

  if (abs(diffMotor) > toleranz) {
    if (linkeSeite > rechteSeite) {
      meinMotor.step(15);  // Links ist heller -> Stepper dreht nach links
      Serial.println("-> Stepper dreht nach links");
    } else {
      meinMotor.step(-15); // Rechts ist heller -> Stepper dreht nach rechts
      Serial.println("-> Stepper dreht nach rechts");
    }
  }

  // --- 2. SERVOS (Oben vs. Unten - gegensätzlich) ---
  // Summe obere Ecken (A0 + A1) gegen Summe untere Ecken (A2 + A3)
  int obereSeite = wertA0 + wertA1;
  int untereSeite = wertA2 + wertA3;
  int diffServo = obereSeite - untereSeite;

  if (abs(diffServo) > toleranz) {
    if (obereSeite > untereSeite) {
      servoWinkel += 2; // Oben ist heller
      Serial.println("-> Servos bewegen sich in Richtung Oben");
    } else {
      servoWinkel -= 2; // Unten ist heller
      Serial.println("-> Servos bewegen sich in Richtung Unten");
    }

    // Begrenzung, damit die Servos nicht über 0° oder 180° drehen
    servoWinkel = constrain(servoWinkel, 0, 180);
    
    // Beide Servos ansteuern (der zweite läuft spiegelverkehrt mit 180 - winkel)
    meinServo1.write(servoWinkel);
    meinServo2.write(180 - servoWinkel);
    
    Serial.print("Servo 1 Winkel: "); Serial.print(servoWinkel);
    Serial.print("\tServo 2 Winkel: "); Serial.println(180 - servoWinkel);
  }
}

void loop() {
  ldrAuslesen();
  graphZeichnen();
  motorenSteuern();
  
  delay(100); // Kurze Pause für den Seriellen Monitor
}
