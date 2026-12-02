#include <bitset>
#include <iostream>
#include <climits>
#include <cfloat>
#include <cstdint>

//Notes to self:
//Window should be 640 bits and entire bit array
//should be 1216 bits
//These are divisible by 64, and closest to original 1200, 600
//bits for bit array and window 

class pitch{
    public:
        //variables:
        float pitch = FLT_MAX; 

        //functions:
        void EstimatePitch(float* array);
        void EstimatePitch(uint8_t* array);

    private:
        //variables:
        static constexpr int numOfBits = 1200; 
        static constexpr int numOfWindowBits = 600;

        int sampleRate = 44100; 
        int maxCount = 0; 
        int minCount = INT_MAX; 
        int estimation = 0; 

        float maxFrequency = 500.f; 
        float minFrequency = 80.f; 
        float minimumPeriod = float(sampleRate) / maxFrequency; 
        float maxPeriod = float(sampleRate) / minFrequency; 

        std::bitset<numOfBits> Bits;
        std::bitset<numOfWindowBits> WindowBits;  
        std::bitset<numOfWindowBits> Mask;  

        int correlations[numOfBits-numOfWindowBits];
        float originalSignal[numOfBits]; 

        //functions:
        void CopyBits();
        void CopyMask(int offset);
        void EnterFloatArray(float* array);
        void EnterBinaryArray(uint8_t* array); 
        void AutoCorrelation();
        void Interpolate();
        int Correlate(int x);     
};