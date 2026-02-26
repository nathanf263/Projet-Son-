#include "MyDsp.h"
#include <math.h>

#define AUDIO_INPUTS  1
#define AUDIO_OUTPUTS 1
#define MULT_16 32767.0

MyDsp::MyDsp() :
AudioStream(AUDIO_INPUTS, new audio_block_t*[AUDIO_INPUTS])
{
    rms_threshold = 0.1;   // seuil RMS normalisé (0 → 1)
}

MyDsp::~MyDsp(){}

void MyDsp::update(void) {

    audio_block_t* inBlock;
    audio_block_t* outBlock;

    // Récupère le bloc d'entrée
    inBlock = receiveReadOnly(0);
    if (!inBlock) return;

    // Alloue bloc de sortie
    outBlock = allocate();
    if (!outBlock) {
        release(inBlock);
        return;
    }

    float rms = 0.0f;

    // --- Calcul RMS ---
    for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {

        float currentSample = inBlock->data[i] / MULT_16;

        // sécurité (normalisation)
        if (currentSample > 1.0f) currentSample = 1.0f;
        if (currentSample < -1.0f) currentSample = -1.0f;

        rms += currentSample * currentSample;
    }

    rms = sqrtf(rms / AUDIO_BLOCK_SAMPLES);

    // --- Décision ---
    if (rms > rms_threshold) {
        // on copie le signal original
        for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
            outBlock->data[i] = inBlock->data[i];
        }
    } else {
        // on met du silence
        for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
            outBlock->data[i] = 0;
        }
    }

    transmit(outBlock, 0);

    release(outBlock);
    release(inBlock);
}

void MyDsp::set_rms_threshold(float threshold){
    rms_threshold = threshold;
}