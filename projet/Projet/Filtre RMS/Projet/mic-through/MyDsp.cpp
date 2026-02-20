#include "MyDsp.h"
#include <math.h>
#define AUDIO_OUTPUTS 1

#define MULT_16 32767

MyDsp::MyDsp() : 
AudioStream(AUDIO_OUTPUTS, new audio_block_t*[AUDIO_OUTPUTS]),
sine(AUDIO_SAMPLE_RATE_EXACT),
echo(AUDIO_SAMPLE_RATE_EXACT,10000)
{
  echo.setDel(10000);
  echo.setFeedback(0.5);
}

MyDsp::~MyDsp(){}

// set sine wave frequency
void MyDsp::setFreq(float freq){
  sine.setFrequency(freq);
}

void MyDsp::update(void) {
  audio_block_t* outBlock[AUDIO_OUTPUTS];
  int16_t samples[AUDIO_BLOCK_SAMPLES];
  for (int channel = 0; channel < AUDIO_OUTPUTS; channel++) {
    outBlock[channel] = allocate();
    if (outBlock[channel]) {
      float rms = 0;
      for (int k = 0; k < AUDIO_BLOCK_SAMPLES ; k++){
        float currentSample = echo.tick(sine.tick())*0.5;
        currentSample = max(-1,min(1,currentSample));
        int16_t val = currentSample*MULT_16;
        rms += val*val;
        samples[k] = val;
      }
      rms = sqrt(rms/AUDIO_BLOCK_SAMPLES);
      if (rms > float(threshold)){
        for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
          outBlock[channel]->data[i] = samples[i];
        }
        transmit(outBlock[channel], channel);
      }
      release(outBlock[channel]);
    }
  }
}
void MyDsp::set_rms_threshold(int threshold){
  rms_threshold = threshold;
}
