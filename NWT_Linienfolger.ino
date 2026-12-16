#include <Adafruit_Motorshield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *motorL = AFMS.getMotor(1);
Adafruit_DCMotor *motorR = AFMS.getMotor(2);

void setup() {
 AFMS.begin();
}
void loop() {
sensorwert0=analogRead(eingang);
sensorwert1=analogRead(eingang1);
motorL->setSpeed(50);
motorR->setSpeed(50);
motorL->run(FORWARD);
motorR->run(FORWARD);

if(sensorwert0<17){
motorL->setSpeed(50);
motorR->setSpeed(10);
motorL->run(FORWARD);
motorR->run(BACKWARD);
}
if(sensorwert1<17){
motorL->setSpeed(10);
motorR->setSpeed(50);
motorL->run(BACKWARD);
motorR->run(FORWARD);
}

}
