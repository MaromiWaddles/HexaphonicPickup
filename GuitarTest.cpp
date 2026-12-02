#define DR_WAV_IMPLEMENTATION
#include "dr_wav.h"
#include "midiOut.h"
#include <string>

const int frameSize = 64*18; //Size of default frame for midiOut

//Checks to make sure the file opened
void CheckOpen(drwav& wav, const std::string& name){
    if(!drwav_init_file(&wav, name.c_str(), NULL)){
        printf("Failed to open file\n"); 
    }
    return;
}

//Simply runs a guitar sample
void RunTests(drwav& wav, midiOut& genMidi){
    //Get buffer size and allocate memory for a float array
    size_t buffer = wav.totalPCMFrameCount * wav.channels; 
    float* signal = (float*)malloc(buffer * sizeof(float));
    //Wav data to float and stores in float array
    drwav_read_pcm_frames_f32(&wav, wav.totalPCMFrameCount, signal);
    //Prints information for loaded file
    printf("Loaded %zu samples at %u Hz\n", buffer, wav.sampleRate);

    //Calculate floor of runs using buffer and framesize (95 in this case)
    int runs = buffer/frameSize;
    float* midiSignalData; 

    //Run the algorithm 
    for(int i=0; i < runs; i++){
        midiSignalData = &signal[i * frameSize];

        genMidi.Run(midiSignalData);
    }

    drwav_uninit(&wav);
    free(signal);
}

int main(){
    drwav E;
    drwav Asharp;
    drwav hE; 
    
    CheckOpen(E, "../LowE.wav");
    CheckOpen(Asharp, "../Asharp.wav");
    CheckOpen(hE, "../HighE.wav");

    midiOut toMidi; 

    RunTests(E, toMidi);
    RunTests(Asharp, toMidi);
    RunTests(hE, toMidi);

    toMidi.WriteOut("GuitarTest.mid");

    return 0; 
}