#include "../include/midiOut.h"

midiOut::midiOut(){
    midiFile.absoluteTicks(); 
    //Set it so that we have more control over ticks
    //one quarternote is now 1 millisecond
    int tpq = 1000; 
    midiFile.setTicksPerQuarterNote(tpq);
    midiFile.addTempo(0,0,1000000);

    //List of frequencies and mapped midi integers to it
    frequencyChart.push_back(82.41); mappedKeys.push_back(40);
    frequencyChart.push_back(87.31); mappedKeys.push_back(41);
    frequencyChart.push_back(92.5); mappedKeys.push_back(42);//2

    frequencyChart.push_back(98);   mappedKeys.push_back(43);//2.5
    frequencyChart.push_back(103.8); mappedKeys.push_back(44);
    frequencyChart.push_back(110); mappedKeys.push_back(45);

    frequencyChart.push_back(116.5); mappedKeys.push_back(46);//3
    frequencyChart.push_back(123.5); mappedKeys.push_back(47);
    frequencyChart.push_back(130.8); mappedKeys.push_back(48);

    frequencyChart.push_back(138.6); mappedKeys.push_back(49);//3.5
    frequencyChart.push_back(146.8); mappedKeys.push_back(50);
    frequencyChart.push_back(155.6); mappedKeys.push_back(51);

    frequencyChart.push_back(164.8); mappedKeys.push_back(52);//4
    frequencyChart.push_back(174.6); mappedKeys.push_back(53);
    frequencyChart.push_back(185); mappedKeys.push_back(54);

    frequencyChart.push_back(196); mappedKeys.push_back(55);//4.5
    frequencyChart.push_back(207.7); mappedKeys.push_back(56);
    frequencyChart.push_back(220); mappedKeys.push_back(57);
    
    frequencyChart.push_back(233.1); mappedKeys.push_back(58);//5
    frequencyChart.push_back(246.9); mappedKeys.push_back(59);
    frequencyChart.push_back(261.6); mappedKeys.push_back(60);//Middle C 

    frequencyChart.push_back(277.2); mappedKeys.push_back(61);//5.5
    frequencyChart.push_back(293.7); mappedKeys.push_back(62);
    frequencyChart.push_back(311.1); mappedKeys.push_back(63);

    frequencyChart.push_back(329.6); mappedKeys.push_back(64);//6
    frequencyChart.push_back(349.2); mappedKeys.push_back(65);
    frequencyChart.push_back(370); mappedKeys.push_back(66);

    frequencyChart.push_back(392); mappedKeys.push_back(67);//6.5
    frequencyChart.push_back(415.3); mappedKeys.push_back(68);
    frequencyChart.push_back(440); mappedKeys.push_back(69);

    frequencyChart.push_back(466.2); mappedKeys.push_back(70);//7
    frequencyChart.push_back(493.9); mappedKeys.push_back(71);
    frequencyChart.push_back(523.3); mappedKeys.push_back(72);

    frequencyChart.push_back(554.4); mappedKeys.push_back(73);//7.5
    frequencyChart.push_back(587.3); mappedKeys.push_back(74);
}

//Checks a group of 3 frequencies to determine if a 
//note is found
int midiOut::Check(int x, float checker){
    for(int i=x; i < x+3; i++){
        if(abs(detector.pitch - frequencyChart[i]) <= checker){
            return i; 
        }
    }
    return -1; //If no not is found, send -1 flag
}

//Determines what possible note we are in after a transient
int midiOut::DetermineNote(){
    int start = 0; 

    //For loop checks all groups of 3 in frequency chart (above)
    for(float i=2; i < 7.4; i+=0.5){
        //A value is generated that correlates to a note or not
        //if we have a note then return it
        int value = Check(start, i); 
        if(value != -1){
            return value; 
        }
        start += 3; //shift to next group of three
    }

    //Check last two possible frequencies 
    for(int i=frequencyChart.size()-2; i < frequencyChart.size(); i++){
        if(abs(detector.pitch - frequencyChart[i]) <= 7.5){
            return i; 
        }
    }

    //If no note is detected, then send -1 flag for transient/no note
    return -1; 
}

//Turns note on or off 
void midiOut::TurnOffOrOnNote(){
    //If note is on and there is no discontinuity, then simply continue 
    //to determine what the pitch bend is
    if(NoteOn && (abs(previousPitch - detector.pitch) <= PITCHCHANGE)){
        return; 
    }

    //If note is on but there is a large discontinuity between signals, then
    //this implies a break/transient 
    if((NoteOn && (abs(previousPitch - detector.pitch) > PITCHCHANGE))){
        midiFile.addNoteOff(track, time, channel, currentNote);
        midiFile.addPatchChange(track, time, channel, 0);
        NoteOn = false; 
        return; 
    }

    //Determine what note we might be in 
    int check = DetermineNote(); 

    //If note is off and there is truly a possible note detected, then 
    //write a note and turn note on
    if(!(NoteOn) && (check != -1)){
        currentNote = mappedKeys[check]; 
        midiFile.addNoteOn(track, time, channel, currentNote, velocity);
        NoteOn = true; 
    }
}

//Write called when there is no more signal to look at
//User calls write out 
void midiOut::WriteOut(std::string fileName){
    //If note on, then turn it off before write out
    if(NoteOn){
        midiFile.addNoteOff(track, time, channel, currentNote);
    }
    //Sort tracks and write
    midiFile.sortTracks(); 
    midiFile.write(fileName);
}

//Main function that runs the signal to midi 
void midiOut::Run(float* array){
    //Grab signal and determine pitch via bit YIN 
    signal = array; 
    detector.EstimatePitch(signal);

    //Turn note on or off
    TurnOffOrOnNote(); 

    //If note is still on, then we know we need to determine pitch bend
    if(NoteOn){
        int noteIndex = DetermineNote();
        float semitoneHz = frequencyChart[noteIndex] * (pow(2.0f, 1.f/12.f) - 1.f);
        float bend = (detector.pitch - frequencyChart[noteIndex]) / semitoneHz;

        //Sanity checking 
        if(bend < -1.f){
            bend = -1.f; 
        }
        if(bend > 1.f){
            bend = 1.f; 
        }

        midiFile.addPitchBend(track, time, channel, bend);
    }

    //Finish loop by setting new previousPitch and increment time
    //by 26ms 
    previousPitch = detector.pitch; 
    time += MS; 
}