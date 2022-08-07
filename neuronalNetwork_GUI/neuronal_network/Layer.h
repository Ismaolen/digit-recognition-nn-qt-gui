//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//
#pragma once
#include <vector>
#include <cmath>
using namespace std;

class Layer
{
public:
    /// \brief Deklaration eines Konstrukur diese setzt den Size der member Vektoren mittels den übergebenen Variablen
    Layer(int neuronCount, int WCount);
    /// \brief Diese Funktion initializiert alle Elemente der member Vektoren der Klasse mit einem 0.0f
    void reset();
    /// \brief Diese Funktion weißt die Elemente der Member Vektoren einen Zufälligen Zahl zu.
    /// Das Zufällige Zahl wird um 0.x gerundet
    void randomize();
    /// \brief Durch diese Funktion und den übergeben Parameter wird der erste Layer in der Liste mit dem Wert Neue_Wert intializiert. Dadruch ist das die Erste Schritt um den neuron_position zu aktivieren
    /// \param neuron_position ist die Nummer das neuron_position der mit einem Wert initialziert wird
    /// \param Neue_Wert ist die Wert mit dem der neuron_position gesetzt wird.


    int neuronCount; // Steht für die Anzahl der übergebenen Neuronen.
    int WCount; // steht für die Gewicht der übergebene
    //vector<float> a; // steht für den Aktivierungsvector
    float *a;
    //vector<float> z;  // steht für die Hiddensschicht der sich hinter den Aktivierungsschicht befindet.
    float *z;
    /// Steht für die Anzahl der Schichten eines Neurones,
    /// bzw was für ein Gewicht zwischen den schichten es gibt oder besser gesagt,
    /// wie viel lines zwischen den neuron es gibt
    /// Gewicht m_weight
    //vector<vector<float>> W;
    float **W;
    //vector<float> bias;
    float *bias;
    //std::vector<float> dEdA; // ableitung Kostenfunktion zu aktivierungsfunktion
    float *dEdA;
    //std::vector<std::vector<float>> dEdW; // Ableitung der Kosten Funktion nach w // W: Gewichte
    float **dEdW;
    //std::vector<float> dEdB; /// Ableitung der Kostenfunktion nach die B Schichten
    float *dEdB;
};



#ifndef LAYER_H
#define LAYER_H

#endif // LAYER_H
