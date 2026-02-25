#include <Audio.h>
#include "Projet.h"

Projet MyDsp;

AudioInputI2S in;
AudioOutputI2S out;
AudioControlSGTL5000 audioShield;
AudioConnection patchCord0(in,0,out,0);
AudioConnection patchCord1(in,0,out,1);

void setup() {
  Serial.begin(9600);
  AudioMemory(6);
  audioShield.enable();
  audioShield.inputSelect(AUDIO_INPUT_MIC);
  audioShield.micGain(10); // in dB
  audioShield.volume(1);
}

void loop() {
  int sensorValue = analogRead(A0);
  float cutoff = map(sensorValue,0,1023, 20 , 20000);
  MyDsp.setParamValue("Cutoff", cutoff);
  delay(100);
}
