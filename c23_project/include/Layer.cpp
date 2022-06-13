//
// Created by ismail on 10.06.22.
//
#include "Layer.h"
/// \brief Implementierung  Ein Konstruktur
Layer::Layer(int neuronanzahl, int abschicht_anzahl):
        m_neuron_anzahl(neuronanzahl),
        m_gewicht_anzahl(abschicht_anzahl)
{
    // Zuweisung der VerktorenSize die Anzahl der neuronen
    // Bei 2D Vectoren wird der Anzahl der Layers und die Neuronen Anzahl mit angegeben
    m_W.resize(neuronanzahl);
    for(int i = 0; i < m_neuron_anzahl; i++){
        m_W[i].resize(m_gewicht_anzahl);
    }
    m_dCdW.resize(m_neuron_anzahl);
    for(int i = 0; i < m_neuron_anzahl; i++){
        m_dCdW[i].resize(m_gewicht_anzahl);
    }
    m_a.resize(m_neuron_anzahl);
    m_bias.resize(m_neuron_anzahl);
    m_dCdA.resize(m_neuron_anzahl);
    m_dCdB.resize(m_neuron_anzahl);
    m_z.resize(m_neuron_anzahl);
    reset_vectoren();
    randomize();

}
void Layer::reset_vectoren() {
    for(int i = 0; i < m_neuron_anzahl; i++){
        m_dCdA[i] = 0.0f;
        m_dCdB[i] = 0.0f;
        for(int j = 0; j < m_gewicht_anzahl; j++){
            m_dCdW[i][j] = 0.0f; // wir inizializieren jeden neuron mit seine Abschischt mit null
        }
    }
}
void Layer::randomize() {
    for(int i = 0; i < m_neuron_anzahl; i++) {
        // Wir dividieren rand_zahl durch Rand_Mak damit wir eine Zahl zwischen 0 und 1 Kriegen dann Multiplizieren diese mit
        // 2 um Fehler zur beheben und dann subtrahieren wir -1 um den korrekten Zahl zu bekommen der zwischen 0 und 1 oder 0 und -1 liegt
        m_bias[i] = 2 * ((static_cast <float> (rand())) / (static_cast <float> (RAND_MAX))) - 1;
        for (int j = 0; j < m_gewicht_anzahl; j++) {
            m_W[i][j] = 2 * ((static_cast <float> (rand())) / (static_cast <float> (RAND_MAX))) - 1;
        }
    }
}

