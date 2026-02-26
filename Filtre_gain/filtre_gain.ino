#include <Audio.h>
#include "MyDsp.h"

MyDsp Dsp ; 
AudioInputI2S in;
AudioOutputI2S out;
AudioControlSGTL5000 audioShield;

AudioConnection patchCordIn(in, 0, Dsp, 0);

AudioConnection patchCord0(Dsp, 0, out, 0);
AudioConnection patchCord1(Dsp, 0, out, 1);

// Analyseurs
AudioAnalyzePeak peak_in;
AudioAnalyzePeak peak_out;
AudioConnection patchPeakIn(in, 0, peak_in, 0);
AudioConnection patchPeakOut(Dsp, 0, peak_out, 0);

void setup() {
  Serial.begin(115200);  
  delay(1000);           
  
  AudioMemory(20);       
  audioShield.enable();
  audioShield.inputSelect(AUDIO_INPUT_MIC);
  audioShield.micGain(20);  
  audioShield.volume(0.7);
  
  Serial.println("Démarré !");
}

void loop() {
  int sensorValue = analogRead(A0);
  float threshold = sensorValue * 0.15 / 1023.0;  
  Dsp.set_threshold(threshold);
  if (peak_in.available() && peak_out.available()) {
    float input = peak_in.read() * 1000.0;
    float output = peak_out.read()* 1000.0;
  
  Serial.print("Input:");
  Serial.print(input);
  Serial.print(" Output:"); 
  Serial.print(output);
  Serial.print(" Seuil:"); 
  Serial.println(threshold * 1000.0);
  }
  
  delay(50);
}