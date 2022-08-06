//
// Created by ismail on 10.06.22.
//
#include "Layer.h"
using namespace  std;
/// \brief Implementierung  Ein Konstruktur

        Layer::Layer(int neuronCount, int WCount):
                neuronCount(neuronCount), WCount(WCount){
            //W.resize(neuronCount);
            W = new float*[neuronCount];
            for (int i = 0; i < neuronCount; i++) {
                //W[i].resize(WCount);
                W[i] = (new float [WCount]);
            }
            //dEdW.resize(neuronCount);
            dEdW = new float*[neuronCount];
            for (int i = 0; i < neuronCount; i++) {
                //dEdW[i].resize(WCount);
                dEdW[i] = (new float [WCount]);
            }
            //a.resize(neuronCount);
            //bias.resize(neuronCount);
            //dEdA.resize(neuronCount);
            //dEdB.resize(neuronCount);
            //z.resize(neuronCount);
            bias = (float *)malloc(neuronCount *sizeof( float));
            a = (float *)malloc(neuronCount *sizeof( float));
            z = (float *)malloc(neuronCount *sizeof( float));
            dEdA = (float *)malloc(neuronCount *sizeof( float));
            dEdB = (float *)malloc(neuronCount *sizeof( float));
            reset();
            randomize();
        }


void Layer::reset() {
    for(int i = 0; i < neuronCount; i++){
        dEdA[i] = 0.0f;
        dEdB[i] = 0.0f;
        for(int j = 0; j < WCount; j++){
            dEdW[i][j] = 0.0f; // wir inizializieren jeden neuron mit seine Abschischt mit null
        }
    }
}
void Layer::randomize() {
    for(int i = 0; i < neuronCount; i++) {
        // Wir dividieren rand_zahl durch Rand_Mak damit wir eine Zahl zwischen 0 und 1 Kriegen dann Multiplizieren diese mit
        // 2 um Fehler zur beheben und dann subtrahieren wir -1 um den korrekten Zahl zu bekommen der zwischen 0 und 1 oder 0 und -1 liegt
        bias[i] = 2 * ((static_cast <float> (rand())) / (static_cast <float> (RAND_MAX))) - 1;
        for (int j = 0; j < WCount; j++) {
            W[i][j] = 2 * ((static_cast <float> (rand())) / (static_cast <float> (RAND_MAX))) - 1;
        }
    }
}
