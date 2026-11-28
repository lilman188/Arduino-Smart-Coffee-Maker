#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <Servo.h>
#include <IRremote.hpp>

// DS1302
ThreeWire myWire(7, 6, 8);
RtcDS1302<ThreeWire> Rtc(myWire);

// Servo
Servo servo;
const int servoPin = 9;

// IR vevő
#define IR_RECEIVE_PIN 2

// Megjegyzi, hogy az adott napon már lefutott-e a 07:00
int lastDay = -1;


// Servo mozgatása
void moveServo()
{
  Serial.println("Servo mozgas indul");

  // 0 -> 180
  for (int angle = 0; angle <= 180; angle++)
  {
    servo.write(angle);
    delay(10);
  }

  // 180 -> 0
  for (int angle = 180; angle >= 0; angle--)
  {
    servo.write(angle);
    delay(10);
  }

  Serial.println("Servo mozgas kesz");
}


void setup()
{
  Serial.begin(9600);

  // Servo
  servo.attach(servoPin);
  servo.write(0);

  // RTC
  Rtc.Begin();

  // IR
  IrReceiver.begin(IR_RECEIVE_PIN);

  Serial.println("Program elindult");
}


void loop()
{
  // =========================
  // IR távirányító
  // =========================

  if (IrReceiver.decode())
  {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("IR kod: ");
    Serial.println(code, HEX);

    // F30CFF00 = kiválasztott gomb
    if (code == 0xF30CFF00)
    {
      Serial.println("Távirányító gomb megnyomva");

      moveServo();
    }

    IrReceiver.resume();
  }


  // =========================
  // DS1302 idő
  // =========================

  RtcDateTime now = Rtc.GetDateTime();

  Serial.print(now.Hour());
  Serial.print(":");

  if (now.Minute() < 10)
  {
    Serial.print("0");
  }

  Serial.print(now.Minute());
  Serial.print(":");

  if (now.Second() < 10)
  {
    Serial.print("0");
  }

  Serial.println(now.Second());


  // =========================
  // Automatikus mozgás 07:00-kor
  // =========================

  if (now.Hour() == 19 &&
      now.Minute() == 53 &&
      lastDay != now.Day())
  {
    Serial.println("07:00 - Automatikus servo mozgas");

    moveServo();

    lastDay = now.Day();
  }


  delay(500);
}
