/*
  I have taken this example, and used it to test my button logic! Kinda of my working
  draft of how I will implement differnetiating between track and album logic with a single button

  
  Button

  Turns on and off a light emitting diode(LED) connected to digital pin 13,
  when pressing a pushbutton attached to pin 2.

  The circuit:
  - LED attached from pin 13 to ground through 220 ohm resistor
  - pushbutton attached to pin 2 from +5V
  - 10K resistor attached to pin 2 from ground

  - Note: on most Arduinos there is already an LED on the board
    attached to pin 13.

  created 2005
  by DojoDave <http://www.0j0.org>
  modified 30 Aug 2011
  by Tom Igoe

  This example code is in the public domain.

  https://docs.arduino.cc/built-in-examples/digital/Button/
*/

#define BUTTON_PIN 5
#define LED_PIN 21


unsigned long currentMillis;
const unsigned long holdTime = 1000; //hold for 1 second
const unsigned long pressTime = 100;
unsigned long buttonPressStartTime;
unsigned long buttonReleaseTime;
int lastButtonState;


void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  lastButtonState = 1;
  currentMillis = millis();
  buttonReleaseTime = currentMillis;
  buttonPressStartTime = currentMillis;

}


  

void loop() {


  //---------------------- Holding/pressing button logic with Serial monitor---------------//
  /*
  https://forum.arduino.cc/t/using-millis-for-timing-a-beginners-guide/483573

  currentMillis = millis();

  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState != lastButtonState){
    if (buttonState == 0){
      buttonPressStartTime = currentMillis;
    } else{
        buttonReleaseTime = currentMillis;
        if (buttonReleaseTime - buttonPressStartTime >= holdTime){
          Serial.println("Held!");
          } 
        else if (buttonReleaseTime - buttonPressStartTime > pressTime) {
          Serial.println("Pressed!");
        }  
    }
  }
  lastButtonState = buttonState;
  */




  /*---------------Simple Press Logic with light------------------*/
  // read the state of the switch/button:
  /*int button_state = digitalRead(BUTTON_PIN);

  if (button_state == 0){
    digitalWrite(LED_PIN, LOW);
  }
  else{
    digitalWrite(LED_PIN, HIGH);
  }
  */
}
