#include "signalGenerator.h"
#include "midiOut.h"

const int frameSize = 64*18;
const int instances = 500; //instances of pitch detection ~= 13s 

int main() {
    //First generate a pitch/drift and midi algorithm class
    SG sg(44100, frameSize, 0.5, 0.3, 0.2, 0, 0);
    midiOut algo; 

    float pitchDrift = 0; 
    int offset = 0; 
    //Loop for first signal
    for(int i=0; i < instances/2; i++){
        sg.SetSignal(82+pitchDrift, offset); //E1 your midi roll might have it as E2 (can vary by DAW)

        algo.Run(sg.signal);

        //Drift pitch
        if(i < 100){
            pitchDrift += 0.03; 
        }
        if(i > 150){
            pitchDrift -= 0.05; 
        }
        offset += frameSize; 
    }

    //Simply just some garbage to emulate a noisy transient; 
    SG noisy(44100, frameSize, 0.1, 0.1, 0.1, 0.1, 1);
    noisy.SetSignal(1000, 0);
    algo.Run(noisy.signal);

    pitchDrift = 0; 
    offset = 0; 
    //Loop for breaking to new note
    for(int i=0; i < instances/2; i++){
        if(i < 100){
            //Slightly flat C2 
            sg.SetSignal(130.5, offset); //C2 your midi roll might have it as C3 (can vary by DAW) 
            algo.Run(sg.signal);
        } else {
            //Slightly sharp A1
            sg.SetSignal(110.5, offset); //A1 your midi roll might have it as A2 (can vary by DAW)
            algo.Run(sg.signal);
        }

        offset += frameSize; 
    }

    algo.WriteOut("TestOutput.mid"); 

    return 0;
}