//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//
#pragma once
#include <cmath>
#include <vector>
#include "Layer.h"
using namespace std;
using std::cout;
using std::endl;
using std::boolalpha;
class Network
{
public:
    Network()= default;
    Network(int layer_anzahl, int anzahl_input_layer, int anzahl_hiddens, int anzahl_output_layer);
    ~Network();
    void set_input_Value(float input_value, int index);
    void think();
    void richtige_antwort_finden(int richtige_antwort);
    void learn_Phase(float learnRate, int batchSize);
    void applyLearned();
    float get_Cost()
    {
        return m_kosten;
    }
    int ist_richtig(){
        return m_ist_richtig;
    }
    int getAntwort(){
        return m_antwort;
    }

    Network& operator=(const Network &other);

private:
    int m_layer_anzahl{};
    int m_anzahl_input_layer{};
    int m_anzahl_output_layer{};
    int m_anzahl_hiddens{};
    vector<Layer*> layer_liste;
    vector<float> m_richtige_antwort;
    float m_kosten{};
    bool m_ist_richtig{};
    int m_antwort{};
};

#ifndef C23_PROJECT_NETWORK_H
#define C23_PROJECT_NETWORK_H

#endif //C23_PROJECT_NETWORK_H
