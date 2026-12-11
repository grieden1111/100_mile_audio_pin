/*
I am creating this off of earlephilhower's PlayWAVFromPROGMEM and PlayOpusFromLittleFS from his ESP8266Audio github
*/

#include <Arduino.h>
#include <LittleFS.h>

#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

//changed from const int cause i saw a project using #define, and seemed more understandable to me
//dont know if ill have to revert back to const int
//i know that i will need to save audio and track #s during deep sleep, as program memory is restarted.
#define I2S_BCLK 7
#define I2S_LRC 4
#define I2S_DIN 2

#define BUTTON_PIN 5

bool lastPress = false; //if you make a table with 'press' and 'lastPress,' youll see why this is necessary. Gives the computer memory, kinda like a flip-flop in a computer.
unsigned long lastChangeMs = 0; //needs to be unsigned long because number will be getting huge


AudioGeneratorWAV *wav = nullptr;
AudioFileSourceLittleFS *file = nullptr;
AudioOutputI2S *out = nullptr;

void startAudioClip() {
    Serial.println("Made it to the startAudioClip function");
    //if (wav->isRunning()) wav->stop();
    if (file) {
      delete file;
      file = nullptr;
    }
    file = new AudioFileSourceLittleFS("/audio1.wav");
    if (!file->isOpen()) {
      Serial.println("Failed to open audio file");
      return;
    }
    bool ok = wav->begin(file, out);
    Serial.println(ok ? "begin ok" : "begin failed");
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  //should not happen if LittleFS was formatted correctly before, but good check
  if (!LittleFS.begin(false)){
    Serial.println("An error occured while mounting LittleFS");
    return;
  }
  //for debugging
  audioLogger = &Serial;
  //setting up audio
  out = new AudioOutputI2S();
  out->SetPinout(I2S_BCLK, I2S_LRC, I2S_DIN);
  wav = new AudioGeneratorWAV();
}

void loop() {
  if (!wav){
    delay(1000);
    return;
  }

  //int buttonState = digitalRead(BUTTON_PIN);  

  //0 means button was pressed, since we pulled the button input high
  bool pressed = (digitalRead(BUTTON_PIN) == 0)? true : false;
 
  if (wav->isRunning()){
      if (!wav->loop()) wav->stop();
  }
  if (pressed != lastPress && millis() - lastChangeMs > 30){
    lastChangeMs = millis();
    lastPress = pressed;
    //only reaches inside if statement if i did indeed press the button and there is no audio playing
    if (pressed && !wav->isRunning()) {
      Serial.println("Button pressed");
      startAudioClip();
    }
  } 
}


    

  
  

  

