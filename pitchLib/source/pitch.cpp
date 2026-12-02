#include "../include/pitch.h"


void pitch::AutoCorrelation(){
    CopyBits();

    for(int i=1; i < numOfBits-numOfWindowBits; i++){
        CopyMask(i);

        correlations[i-1] = Correlate(i);
    }

    //Part that handles harmonics 
    float subharomicThreshold = 0.15 * float(maxCount); 
    int maxDeviation = estimation / minimumPeriod; 

    for(int deviation = maxDeviation; deviation != 0; deviation--){
        bool alter = true; 

        float multiply = 1.f / deviation; 

        for(int i=1; i != deviation; i++){
            int subPeriod = i * estimation * multiply; 
            
            if(correlations[subPeriod] > subharomicThreshold){
                alter = false; 
                break; 
            }
        }

        if(alter){
            estimation = estimation * multiply; 
            break; 
        }
    }
}

void pitch::Interpolate(){
    float* startingEdge = originalSignal; 
    float edge1 = originalSignal[0];
    float edge2 = edge1;
    
    while((edge1 > 0 && edge2 > 0) || (edge1 <= 0 && edge2 <= 0)){
        edge1 = edge2; 
        startingEdge++; 
        edge2 = *startingEdge; 
    }

    float dy = edge2 - edge1; 
    float dx1 = -edge1/dy;
    
    float* endingEdge = &originalSignal[estimation-1];
    edge1 = *endingEdge; 
    edge2 = edge1; 

    while((edge1 > 0 && edge2 > 0) || (edge1 <= 0 && edge2 <= 0)){
        edge1 = edge2; 
        endingEdge++; 
        edge2 = *endingEdge; 
    }

    dy = edge2 - edge1; 
    float dx2 = -edge1/dy;

    float samples = (endingEdge - startingEdge) + (dx2 - dx1);

    pitch = float(sampleRate) / samples; 
}

//generates the pitch estimate via autocorrelation and 
//linear interpolation 
void pitch::EstimatePitch(float* array){
    EnterFloatArray(array);
    AutoCorrelation(); 
    Interpolate();
}

void pitch::EstimatePitch(uint8_t* array){
    //Reset
    maxCount = 0; 
    minCount = INT_MAX; 
    estimation = 0; 


    EnterBinaryArray(array);
    AutoCorrelation(); 

    pitch = sampleRate/estimation; 
}

void pitch::CopyBits(){
    for(int i=0; i < numOfWindowBits; i++){
        WindowBits[i] = Bits[i]; 
    }
}

void pitch::CopyMask(int offset){
    for(int i=0; i < numOfWindowBits; i++){
        Mask[i] = Bits[i+offset]; 
    }
}

//Correlation is computed with XOR over And
//And makes sense because it means we are generating a 1 when the signal is the 
//same on the 1, but when the signal is both 0s, we lose than information
//Xor is better because we generate 0 for 00, and 0 for 11, so we have 
//a way to track both similarities and differences:
int pitch::Correlate(int x){ 
    Mask ^= WindowBits; 
    int count = 0; 
    for(int i=0; i < numOfWindowBits; i++){
        count += Mask[i];
    }

    //Set maxCount to count if count is now larger
    count > maxCount ? maxCount = count : maxCount = maxCount; 
    //Set minCount if count is less than minCount, and set 
    //estimation to current frame
    if(count < minCount){
        minCount = count; 
        estimation = x; 
    }

    return count; 
}

void pitch::EnterFloatArray(float* array){
    for(int i=0; i < numOfBits; i++){
        originalSignal[i] = array[i]; 

        if(array[i] <= 0){
            Bits[i] = 0;
        } else {
            Bits[i] = 1; 
        }
    }
}

void pitch::EnterBinaryArray(uint8_t* array){
    for(int i=0; i < numOfBits; i++){
        Bits[i] = array[i];
    }
}