//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//
#pragma once
#include <fstream>
#include <iostream>
#include <stdint.h>
#include <vector>
#include <sstream>
#include "Network.h"
#include "Reader.h"

class UI{
public:
    UI(){


    }
    void fileReading(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels);
    int onePositiveIntFromStdin(int kleineals, int groessee_als);
    void definition_network_deminision(Network &mynetwork);
    void input_trining_data(int& miniBatchSize, int& numTests, float& learningRate);
    void triningsPhase(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, Reader images, Reader labels);
    void netzwerk_ausgabe_uberpruefen(Reader testImages, Reader testLabels, Network &myNetwork);

};
template<class T> T fromString(const std::string& s) //steht für die Umwandlung von ein string zu double oder int ...
{
    std::istringstream stream (s);
    T t;
    stream >> t;
    return t;
}

#ifndef C23_PROJECT_UI_H
#define C23_PROJECT_UI_H

#endif //C23_PROJECT_UI_H
