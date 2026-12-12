/*
I am creating this off of earlephilhower's PlayWAVFromPROGMEM and PlayOpusFromLittleFS from his ESP8266Audio github
*/


#include <Arduino.h>
//filesystem
#include <LittleFS.h>

//from earlephilower
#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

/*
#include <iomanip>
#include <sstream>
#include <string>
*/

//changed from const int cause i saw a project using #define, and seemed more understandable to me
//dont know if ill have to revert back to const int
//i know that i will need to save audio and track #s during deep sleep, as program memory is restarted.
#define I2S_BCLK 7
#define I2S_LRC 4
#define I2S_DIN 2

#define BUTTON_PIN 5

unsigned long currentMillis;
const int holdTime = 1000;
const int pressTime = 100;
unsigned long buttonPressStartTime;
unsigned long buttonReleaseTime;
int lastButtonState;

AudioGeneratorWAV *wav = nullptr;
AudioFileSourceLittleFS *file = nullptr;
AudioOutputI2S *out = nullptr;

int trackNum = 1;
int albumNum = 1;

/*
simple way of formatting and cycling through audio tracks. Caveat is that the uploader needs to properly name their audio tracks, "/albumX/audioX"
otherwise littlefs just wont find the audio track. Kinda confusing with converting (std::string path = wavFilePath...(!LittleFS.exists(path.c_str()))
std::string wavFilePath(){
  std::ostringstream filename;
  filename  << "/album" << std::setfill('0') << std::setw(2) << albumNum //formats album# to 2 digits always
            << "/audio" << std::setfill('0') << std::setw(2) << trackNum  //formats track# to 2 digits always
            << ".wav";
  return filename.str();
}
*/

String wavFilePath() {
  char path[48];
  snprintf(path, sizeof(path), "/album%02d/audio%02d.wav", albumNum, trackNum);
  return String(path);
}

String filePathAssurance(){
  String path = wavFilePath();
  if (!LittleFS.exists(path)){
    trackNum = 1;
    if (!LittleFS.exists(path)){
      Serial.println("Nothing found at: " + path);
      albumNum = 1;
    }
    path = wavFilePath();
  }
  return path;
}

void nextAlbum() {
  albumNum++;
  trackNum = 1;
  filePathAssurance();
}


void startAudioClip() {
    if (file) {
      delete file;
      file = nullptr;
    }
    String filePath = filePathAssurance();
    file = new AudioFileSourceLittleFS(filePath.c_str());
    if (!file->isOpen()) {
      Serial.println("Failed to open audio file");
      return;
    }
    
    bool ok = wav->begin(file, out);
    //Serial.println(ok ? "begin ok" : "begin failed");
    trackNum++;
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
  if (wav->isRunning()){
      if (!wav->loop()) wav->stop();
  }
  currentMillis = millis();
  //0 means button was pressed, since we pulled the button input high
  int buttonState = digitalRead(BUTTON_PIN);

  //figured out button states and coding 1 button for different press lengths from this article
  https://forum.arduino.cc/t/using-millis-for-timing-a-beginners-guide/483573

  if (buttonState != lastButtonState){
    if (buttonState == 0) buttonPressStartTime = currentMillis;
    //only reaches inside if statement if i did indeed press the button and there is no audio playing
    else {
      buttonReleaseTime = currentMillis;
      //dont want button presses to interrupt already playing sound
      if (!wav->isRunning()){
        //held button down long enough (1 second)
        if (buttonReleaseTime - buttonPressStartTime >= holdTime){
          Serial.println("Switching Albums");
          nextAlbum();
        }
        //didnt hold button down long enough (100ms < startAudioClip < 1 second)
        else if (buttonReleaseTime - buttonPressStartTime > pressTime){
          Serial.println("Playing audio track");
          startAudioClip();
        }
      }
    }
  }
  lastButtonState = buttonState;
}


    

  
  

  

