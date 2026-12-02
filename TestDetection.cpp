#include <cmath>
#include "fastpitch.h"
#include <chrono>
#include <vector>
#include "signalGenerator.h"


int main(){
    //chart of frequencies
    std::vector<float> frequencyChart; 

    frequencyChart.push_back(130.8);
    frequencyChart.push_back(261.6);
    frequencyChart.push_back(523.3);
    frequencyChart.push_back(138.6);
    frequencyChart.push_back(277.2);
    frequencyChart.push_back(554.4);
    frequencyChart.push_back(146.8);
    frequencyChart.push_back(293.7);
    frequencyChart.push_back(587.3);
    frequencyChart.push_back(155.6);
    frequencyChart.push_back(311.1);
    frequencyChart.push_back(82.41);
    frequencyChart.push_back(164.8);
    frequencyChart.push_back(329.6);
    frequencyChart.push_back(87.31);
    frequencyChart.push_back(174.6);
    frequencyChart.push_back(349.2);
    frequencyChart.push_back(92.5);
    frequencyChart.push_back(185);
    frequencyChart.push_back(370);
    frequencyChart.push_back(98);
    frequencyChart.push_back(196);
    frequencyChart.push_back(392);
    frequencyChart.push_back(103.8);
    frequencyChart.push_back(207.7);
    frequencyChart.push_back(415.3);
    frequencyChart.push_back(110);
    frequencyChart.push_back(220);
    frequencyChart.push_back(440);
    frequencyChart.push_back(116.5);
    frequencyChart.push_back(233.1);
    frequencyChart.push_back(466.2);
    frequencyChart.push_back(123.5);
    frequencyChart.push_back(246.9);
    frequencyChart.push_back(493.9);

    using clock = std::chrono::high_resolution_clock;
    auto start = clock::now();

    //Setting up test signal at 44100 sample rate, 10000 samples
    //fundamental at 40%, second at 30%, third at 20% and fourth at 15%, no noise
    SG sg(44100, 10000, 0.2, 0.4, 0.4, 0, 0.01); 
    double avgTime = 0; 

    printf("Bart!\n");

    fastPitch<> detector; 

    for(int i=0; i < frequencyChart.size(); i++){
        sg.SetSignal(frequencyChart[i], 0); //Generate signal

        //Time and estimate pitch from signal
        auto start = clock::now();
        detector.EstimatePitch(sg.signal);
        auto end = clock::now();
        
        std::chrono::duration<double> elapsed = end - start;
        double el = elapsed.count(); 
        //Running avg of time
        avgTime += (el/double(frequencyChart.size())); 

        //Print out if the deviation of pitch estimation exceeds 0.5
        if(abs(detector.pitch - frequencyChart[i]) > 0.5){
            std::cout << "Estimation error! True value: " << frequencyChart[i] << " Estimated value: " << detector.pitch << std::endl; 
            continue; 
        }
        //Print the true and estimated value
        std::cout << "True value: " << frequencyChart[i] << " Estimated value: " << detector.pitch << std::endl; 
    }

    //Run through and look at all the pitches between 80-560
    for(float i=80; i < 560; i+=0.1){
        sg.SetSignal(i, 0);
        detector.EstimatePitch(sg.signal);

        if(abs(detector.pitch - float(i)) > 0.5){
            std::cout << "Estimation error! True value: " << i << " Estimated value: " << detector.pitch << std::endl; 
        }
    }
    std::cout << "Avg Time: " << avgTime << " seconds\n";
}