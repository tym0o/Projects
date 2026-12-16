#include <U8g2lib.h>
#include <Wire.h>

// Display einrichten
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// LDR an A0
int ldrPin = A0;

// Hier speichern wir die 128 Messwerte für den Graphen
int messwerte[128];
int x = 0;

void setup() {
  Serial.begin(9600);
  u8g2.begin();

  // Am Anfang alle Werte im Array auf 0 setzen
  while (x < 128) {
    messwerte[x] = 0;
    x = x + 1;
  }
}

void loop() {
  // LDR auslesen (Wert zwischen 0 und 1023)
  int sensorWert = analogRead(ldrPin);

  // Wert im Seriellen Monitor anzeigen
  Serial.println(sensorWert);

  // Alle alten Werte um eine Position nach links schieben
  int i = 0;
  while (i < 127) {
    messwerte[i] = messwerte[i + 1];
    i = i + 1;
  }

  // Den neuen Wert ganz rechts eintragen und für das Display umrechnen
  // map wandelt den Wert (0-1023) in Pixelhöhe (0-50) um
  int yWert = map(sensorWert, 0, 1023, 0, 50);
  messwerte[127] = 63 - yWert;

  // Display leeren
  u8g2.clearBuffer();

  // Text und aktuellen Wert oben links schreiben
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.setCursor(0, 10);
  u8g2.print("LDR Wert: ");
  u8g2.print(sensorWert);

  // Eine Linie ganz unten als Boden zeichnen
  u8g2.drawHLine(0, 63, 128);

  // Den Graphen Punkt für Punkt zeichnen
  int px = 0;
  while (px < 127) {
    u8g2.drawLine(px, messwerte[px], px + 1, messwerte[px + 1]);
    px = px + 1;
  }

  // Bild an das Display senden
  u8g2.sendBuffer();

  // Kurze Pause
  delay(100);
}
