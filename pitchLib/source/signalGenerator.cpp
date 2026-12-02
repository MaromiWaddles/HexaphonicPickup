#include "../include/signalGenerator.h"

signalGenerator::signalGenerator(int sampleRate, int bufferSize, float fundamentalAmount, 
    float harmonic1Amount, float harmonic2Amount, float harmonic3Amount, float noiseLevel){

    sr = sampleRate; 
    buffer = bufferSize; 
    fundamental = fundamentalAmount; 
    harmonic1 = harmonic1Amount; 
    harmonic2 = harmonic2Amount; 
    harmonic3 = harmonic3Amount;
    noise = noiseLevel; 
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void signalGenerator::SetSignal(float frequency, int offset){
    //Reset vector
    signalArray.clear(); 

    for(int i=0; i < buffer; i++){
        float x = M_PI * 2 * (float(i+offset)/ (float(sr)/frequency)); 
        float y = (float(rand()) / float(RAND_MAX)) * 2.f - 1.f;
        y *= noise;

        y += (std::sin(x) * fundamental) + (std::sin(x*2) * harmonic1) 
        + (std::sin(x*3) * harmonic2) + (std::sin(x*4) * harmonic3);

        signalArray.push_back(y);
    }

    signal = signalArray.data();
}