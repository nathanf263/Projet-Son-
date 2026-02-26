#include "MyDsp.h"

#define AUDIO_INPUTS 1
#define AUDIO_OUTPUTS 1
#define MULT_16 32767.0

MyDsp::MyDsp() : 
AudioStream(AUDIO_INPUTS, new audio_block_t*[AUDIO_INPUTS])
{
  threshold = 0.1;
}

MyDsp::~MyDsp(){}

void MyDsp::update(void) {
  audio_block_t* inBlock;
  audio_block_t* outBlock;
  
  inBlock = receiveReadOnly(0);
  if (!inBlock) return; 
  outBlock = allocate();
  if (outBlock) {
    
    for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
      float currentSample = inBlock->data[i] / MULT_16 ;     
      if (abs(currentSample) > threshold) {
        outBlock->data[i] = inBlock->data[i];
      } else {
        outBlock->data[i] = 0;
      }
    }
    
    transmit(outBlock, 0);
    release(outBlock);
  }
  
  release(inBlock);
}

void MyDsp::set_threshold(float new_threshold){
  threshold = new_threshold;
}