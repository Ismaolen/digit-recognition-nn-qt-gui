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
#include "progressloading.h"
#include <QLabel>
class UI{
public:
    UI(){


    }
    void fileRead(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels);
    int onePositiveIntFromStdin(int kleineals, int groessee_als);
    Network *defNetworkDeminsion(int x, int arg = 30);
    void trining(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, Reader images, Reader labels,int &progresValue, ProgressLoading * progress = nullptr);
    void netzwerkResultCheck(Reader testImages, Reader testLabels, Network &myNetwork, int whichfile, int timeOrTest);
};
template<class T> T fromString(const std::string& s) //steht für die Umwandlung von ein string zu double oder int ...
{
    std::istringstream stream (s);
    T t;
    stream >> t;
    return t;
}

#ifndef UI_H
#define UI_H

#endif // UI_H
