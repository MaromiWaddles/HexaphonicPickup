#include "MidiFile.h"
#include "fastpitch.h"
#include <string>
#include <cmath>

class midiOut{
    public:
        //Functions:
        midiOut(); 
        void WriteOut(std::string fileName); 
        void Run(float* array); 

    private:
        //Variables:
        smf::MidiFile midiFile;
        fastPitch<> detector;
        //chart of frequencies
        std::vector<float> frequencyChart; 
        std::vector<int> mappedKeys; 
        float* signal; 

        bool NoteOn = false; 
        int time = 0; 
        int track = 0; 
        int channel = 1; 
        int velocity = 100; 
        int currentNote = 0; 
        float previousPitch = 0; 
        float PITCHCHANGE = 10.f;
        int MS = 26; 
        
        //Functions:
        int DetermineNote(); 
        int Check(int x, float checker);
        void TurnOffOrOnNote();
};