// Developed by IsIgoingTV 
// Last changes made at 2026-02-08
// Alarm system with ATTiny, PIR-Sensor, Buzzer, pushbutton, green LED and red LED
// This Project is using the Board "ATTinyCore" by Spence Konde.

// Includes
#include <Arduino.h>


// Pinlayout 
const int myPIRSensor = 0;
const int myBuzzer = 1;
const int myPushbutton = 2;
const int myLEDRed = 3;
const int myLEDGreen = 4;

// States of the State-Machine 
const int WAIT = -1;
const int IDLE = 0;
const int STARTUP = 1;
const int MONITORING = 2;
const int ALARM = 3;

// State-variable
int myState = WAIT;




void setup() {
  pinMode(myBuzzer, OUTPUT);
  pinMode(myLEDRed, OUTPUT);
  pinMode(myLEDGreen, OUTPUT);
  pinMode(myPIRSensor, INPUT_PULLUP);
  pinMode(myPushbutton, INPUT_PULLUP);
}



void loop() {

  switch (myState)
  {
    //#########################################################
    case WAIT:

      digitalWrite(myLEDRed, LOW );
      digitalWrite(myLEDGreen, LOW );

      // Transistion
      if ( digitalRead(myPushbutton) == HIGH ) {
        myState = IDLE;
      }
      break;


    //#########################################################
    case IDLE:

      digitalWrite(myLEDGreen, HIGH );
      delay(500);
      digitalWrite(myLEDGreen, LOW );
      delay(500);

      // Transistion
      if ( digitalRead(myPushbutton) == LOW ) {
        myState = STARTUP;
      }
      break;

    //#########################################################
    case STARTUP:

      digitalWrite(myLEDGreen, HIGH );
      tone(myBuzzer, 131);
      delay(1000);

      digitalWrite(myLEDGreen, LOW );
      tone(myBuzzer, 262);
      delay(1000);

      digitalWrite(myLEDGreen, HIGH );
      tone(myBuzzer, 523);
      delay(1000);

      digitalWrite(myLEDGreen, LOW );
      tone(myBuzzer, 1047);
      delay(1000);

      noTone(myBuzzer);

      // Transistion
      if (( digitalRead(myPushbutton) == HIGH ) && ( digitalRead(myPIRSensor) == LOW )) {

        tone(myBuzzer, 131);
        delay(100);
        tone(myBuzzer, 262);
        delay(100);
        tone(myBuzzer, 523);
        delay(100);
        tone(myBuzzer, 1047);
        delay(100);
        tone(myBuzzer, 1047);
        delay(100);
        tone(myBuzzer, 1319);
        delay(100);
        tone(myBuzzer, 1568);

        noTone(myBuzzer);

        myState = MONITORING;
      }
      break;

    //#########################################################
    case MONITORING:

      digitalWrite(myLEDGreen, HIGH );
      delay(20);
      digitalWrite(myLEDGreen, LOW );
      delay(2000);

      // Transistion
      if ( (digitalRead(myPIRSensor) == HIGH) ) {
        myState = ALARM;
      }
      break;

    //#########################################################
    case ALARM:

      digitalWrite(myLEDRed, HIGH );
      tone(myBuzzer, 784);
      delay(100);
      digitalWrite(myLEDRed, LOW );
      noTone(myBuzzer);
      delay(100);

      digitalWrite(myLEDRed, HIGH );
      tone(myBuzzer, 784);
      delay(100);
      digitalWrite(myLEDRed, LOW );
      noTone(myBuzzer);
      delay(100);

      delay(1000);   

      // Transistion
      if ( digitalRead(myPushbutton) == LOW ) {
        myState = WAIT;
      }
      break;
  }
}
