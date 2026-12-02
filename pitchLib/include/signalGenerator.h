#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>

class signalGenerator{
    public:
        //Variables:
        float* signal; 

        //Functions:
        signalGenerator(int sampleRate, int bufferSize, float fundamentalAmount, 
            float harmonic1Amount, float harmonic2Amount, float harmonic3Amount, float noiseLevel); 

        void SetSignal(float frequency, int offset);

    private:
        int sr, buffer; 
        float fundamental, harmonic1, harmonic2, harmonic3, noise; 
        std::vector<float> signalArray; 
};

using SG = signalGenerator;