float A, B, C;
float ki = 0.5;
float kp = 50;
float sollwert;
float istwert;
float regeldifferenz;
float y;
float summe;
unsigned long startZeit = millis();
unsigned long vergangen = millis() - startZeit;
void setup() {
  Serial.begin(9600);
  pinMode(5, OUTPUT);
}

void loop() {
  Eingabe();
  Messen();
  PIRegler();
  Printerscript();
}

void Eingabe() {
  if (Serial.available() > 0) {
    sollwert += Serial.parseInt();
    summe=0;
  }
}

void anAus() {
  digitalWrite(5, HIGH);
  delay(500);
  digitalWrite(5, LOW);
  delay(500);
}
void Heller() {
  for (int i = 0; i < 255; i++) {
    analogWrite(5, i);
    delay(20);
  }
}
void Zeit() {
  if (millis() - startZeit >= 1000) {
    startZeit = millis();
    C += 1;
    Serial.print(C);
    Serial.println(" Sekunden");
    Auslesen();
  }
}
void Auslesen() {
  Serial.print(analogRead(0));
  Serial.println(" Wert");
  B = analogRead(0);
  istwert = -0.5832369 * B + 315.6085421;  //-0.55555 *B + 305.93;
  Serial.print(istwert);
  Serial.println("°Grad");
  Serial.println("");
}

void Messen() {
  delay(1000);
  B = analogRead(0);
  istwert = -0.5832369 * B + 315.6085421;  //-0.55555 *B + 305.93;
}

void PIRegler() {
  regeldifferenz = sollwert - istwert;
  summe += regeldifferenz;
  y = (kp * regeldifferenz) + (ki * summe);
  if (y <= 0) {
    y = 0;
  }
  if (y >= 255) {
    y = 255;
  }
  analogWrite(5, y);
}

void Printerscript() {
  Serial.print("Lampe ");
  Serial.println(y);
  Serial.print("Regeldifferenz ");
  Serial.println(regeldifferenz);
  Serial.print("Sollwert ");
  Serial.println(sollwert);
  Serial.print("Istwert ");
  Serial.println(istwert);
  Serial.println("");
}
