#include <bitset>
#include <iostream>
#include <climits>
#include <cfloat>
#include <cstring>
#include <chrono>

//Notes to self:
//Window should be 576 bits and entire bit array
//should be 1152 bits
//These are divisible by 64, and closest to original 1150, 600
//bits for bit array and window 

//Bit string is 18 uint64s Window is 9 uint64s for YIN 80-400
//A second YIN can be made to cover 400-600  

template<
    int NumOfuints = 18, 
    int NumOfuintsInWindow = 9, 
    int SampleRate = 44100
>
class fastPitch{
    public:
        //variables:
        float pitch = FLT_MAX; 

        //functions:
        void EstimatePitch(float* array);

    private:
        //variables:
        static constexpr int numOfuints = NumOfuints;     //18
        static constexpr int numOfuintsInWindow = NumOfuintsInWindow;   //9
        static constexpr int bitsPerBin = 64; 
        static constexpr int numOfWindowBits = bitsPerBin*numOfuintsInWindow;
        static constexpr int numOfBits = bitsPerBin*numOfuints; 

        uint64_t bits[numOfuints]; 
        uint64_t window[numOfuintsInWindow];

        int sampleRate = SampleRate; 
        int maxCount = 0; 
        int minCount = INT_MAX; 
        int estimation = 0; 

        float maxFrequency = 800.f; 
        float minFrequency = 50.f; 
        float minimumPeriod = float(sampleRate) / maxFrequency; 
        float maxPeriod = float(sampleRate) / minFrequency; 

        int correlations[numOfBits-numOfWindowBits];
        float* originalSignal; 

        //functions:
        void CopyBits();
        void EnterFloatArray(float* array);
        void AutoCorrelation();
        void Interpolate();
        int Correlate(int x);
};

#include "../source/fastpitch.ipp"