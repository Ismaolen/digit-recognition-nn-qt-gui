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
    Layer(int neuronanzahl, int abschicht_anzahl);
    /// \brief Diese Funktion initializiert alle Elemente der member Vektoren der Klasse mit einem 0.0f
    void reset_vectoren();
    /// \brief Diese Funktion weißt die Elemente der Member Vektoren einen Zufälligen Zahl zu.
    /// Das Zufällige Zahl wird um 0.x gerundet
    void randomize();
    /// \brief Durch diese Funktion und den übergeben Parameter wird der erste Layer in der Liste mit dem Wert Neue_Wert intializiert. Dadruch ist das die Erste Schritt um den neuron_position zu aktivieren
    /// \param neuron_position ist die Nummer das neuron_position der mit einem Wert initialziert wird
    /// \param Neue_Wert ist die Wert mit dem der neuron_position gesetzt wird.


    int m_neuron_anzahl; // Steht für die Anzahl der übergebenen Neuronen.
    int m_gewicht_anzahl; // steht für die Gewicht der übergebene
    vector<float> m_a; // steht für den Aktivierungsvector
    vector<float> m_z;  // steht für die Hiddensschicht der sich hinter den Aktivierungsschicht befindet.
    /// Steht für die Anzahl der Schichten eines Neurones,
    /// bzw was für ein Gewicht zwischen den schichten es gibt oder besser gesagt,
    /// wie viel lines zwischen den neuron es gibt
    /// Gewicht m_weight
    vector<vector<float>> m_W;
    vector<float> m_bias;
    std::vector<float> m_dCdA; // ableitung Kostenfunktion zu aktivierungsfunktion
    std::vector<std::vector<float>> m_dCdW; // Ableitung der Kosten Funktion nach w // W: Gewichte
    std::vector<float> m_dCdB; /// Ableitung der Kostenfunktion nach die B Schichten
};



#ifndef C23_PROJECT_LAYER_H
#define C23_PROJECT_LAYER_H

#endif //C23_PROJECT_LAYER_H
