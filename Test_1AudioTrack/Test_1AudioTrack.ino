/*
I am creating this off of earlephilhower's PlayWAVFromPROGMEM and PlayOpusFromLittleFS from his ESP8266Audio github
*/

#include <Arduino.h>
#include <LittleFS.h>

#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

AudioGeneratorWAV *wav = nullptr;
AudioFileSourceLittleFS *file = nullptr;
AudioOutputI2S *out = nullptr;

const int I2S_BCLK = 7;
const int I2S_LRC = 4;
const int I2S_DOUT = 2;

const int buttonPin = 6;

int buttonState = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  pinMode(buttonPin, INPUT);

  if (!LittleFS.begin(false)){
    Serial.println("An error occured while mounting LittleFS");
    return;
  }
  Serial.printf("Sample WAV audio file begins...");

  audioLogger = &Serial;
  file = new AudioFileSourceLittleFS("/audio1.wav");
  if (!file->isOpen()){
    Serial.println("Failed to open audio file");
    return;
  }

  out = new AudioOutputI2S();
  out->SetPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  wav = new AudioGeneratorWAV();
  wav->begin(file,out);
}

void loop() {

  buttonState = digitalRead(buttonPin);

  if (!wav){
    delay(1000);
    return;
  }
/*
  if (buttonState == HIGH){
    Serial.printf("Button Pressed\n");
    delete file;
    file = new AudioFileSourceLittleFS("/audio1.wav");
    wav->begin(file,out);
  }
  else{ 
    if (wav->isRunning()){
      if (!wav->loop()){
        wav->stop(); 
      }
    }
  }
  */


  }
  if (wav->isRunning()){
    if (!wav->loop()){
      wav->stop();
    }
  } else{
    Serial.printf("WAV done\n");
    delay(2000);
    delete file;
    file = new AudioFileSourceLittleFS("/audio1.wav");
    wav->begin(file,out);
  }
  
}
