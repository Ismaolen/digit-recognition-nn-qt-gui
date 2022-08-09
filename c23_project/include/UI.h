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
    void fileRead(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels);
    int onePositiveIntFromStdin(int kleineals, int groessee_als);
    Network *defNetworkDeminsion(int x);
    Network *wichConstruktor(int construktorNum, int hiddenNum);
    void inputTriningData(int& miniBatchSize, int& numTests, float& learningRate);
    void trining(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, Reader images, Reader labels, int timeOrtest, int whichfile = 0);

    void netzwerkResultCheck(Reader testImages, Reader testLabels, Network &myNetwork, int timeOrTest, int whichfile = 0);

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
