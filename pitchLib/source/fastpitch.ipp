//#include "../include/fastpitch.h"

template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
void fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::AutoCorrelation(){
    CopyBits();

    for(int i=1; i < numOfBits-numOfWindowBits; i++){
        correlations[i-1] = Correlate(i);
    }

    //Part that handles harmonics from Joel Guzman ====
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
    } //===========================
}

template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
void fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::Interpolate(){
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
template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
void fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::EstimatePitch(float* array){
    //Reset
    pitch = FLT_MAX; 
    maxCount = 0; 
    minCount = INT_MAX; 
    estimation = 0; 
    
    EnterFloatArray(array);
    AutoCorrelation(); 
    Interpolate();
}

template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
void fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::CopyBits(){
    for(int i=0; i < numOfuintsInWindow; i++){
        window[i] = bits[i]; 
    }
}

//Correlation is computed with XOR over And
//And makes sense because it means we are generating a 1 when the signal is the 
//same on the 1, but when the signal is both 0s, we lose than information
//Xor is better because we generate 0 for 00, and 0 for 11, so we have 
//a way to track both similarities and differences:
template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
int fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::Correlate(int x){ 
    int count = 0; 
    uint64_t savedBit = 0; 
    uint64_t prevSavedBit = 0; 

    //The idea is that we can shift the entire bit string over by 1 rather
    //than moving the window. By doing things in reverse like this, we can
    //save on time by removing if then statements and uneeded memory. 
    for(int i=numOfuints-1; i >= 0; i--){
        savedBit = (bits[i] >> (bitsPerBin-1)) & 1;

        bits[i] <<= 1; 
        bits[i] |= prevSavedBit; 
        prevSavedBit = savedBit; 
    }

    //Now we check correlation:
    for(int i=0; i < numOfuintsInWindow; i++){
        //Simply reusing savedBit here
        savedBit = bits[i]^window[i]; 
        count += __builtin_popcountll(savedBit);
    }

    maxCount = std::max<std::uint32_t>(maxCount, count);
    if (count < minCount){
        minCount = count;
        estimation = x;
    }

    return count; 
}

template<int NumOfuints, int NumOfuintsInWindow, int SampleRate>
void fastPitch<NumOfuints, NumOfuintsInWindow, SampleRate>::EnterFloatArray(float* array){
    //Grab original signal for later interpolation
    originalSignal = array;
    float* tempptr = originalSignal; 
    uint32_t tempBits; 

    //Zero out bits
    memset(bits, 0, numOfuints * sizeof(uint64_t));


    //Nested for loop adds no extra instructions, but removes the division
    //needed when determining which element in the bits array is accessed
    for(int i=0; i < numOfuints; i++){
        for(int z=0; z < bitsPerBin; z++){
            //Take the 32nd bit in the float that gives the sign
            //It is assumed that the sign of 0 is positive here: 
            std::memcpy(&tempBits, &array[z + (i * 64)], sizeof(uint32_t));

            uint64_t sign = ((tempBits >> 31) & 1) ^ 1; //Xor since we want negative to correlate to zero

            //Bit starts at beginning of string
            sign <<= bitsPerBin-1; 

            //Shift bit to the correct position
            //numOfBits & 63 is the same result as modulo (ie numOfBits % bitsPerBin)
            sign >>= z;

            //Add bit to bit array
            bits[i] |= sign; 
            //Increment to next float
            originalSignal++; 
        }
    }
    originalSignal = tempptr; 
}
