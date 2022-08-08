
#include <stdexcept>
#include <iostream>
#include "Network.h"
using namespace std;
/// \brief Implementierung eines Konstruktors. Diese Initiliziert die Membervariablen
/// über die Initilizierungsliste und setzt den Size für Membervectoren
/// \param lyrCount: diese ist die Anzahl der Layer
/// \param inLyrCount: diese ist die Anzahl der Inputs und der nutzer gibt die Anzahl der Pixel eines Bildes
/// \param hiddenCount: diese ist die Anzahl der Hiddens und hiddens ist zwischen inputs_layer und output_layer
/// \param outLyrCount: Diese ist die lezte Stufe bzw Schicht und ist die Anzahl der Outputs.  Der Nutzer gibt die Anzahl der
/// Bilder die ausgegeben werden und geprüft werden um was für ein Ziffern in dem Bild es sich handelt.

Network::Network(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount):
    inLyrCount(inLyrCount), lyrCount(lyrCount),
    outLyrCount(outLyrCount), hiddensCount(hiddenCount) {
    // Fehler Behandlung
    try {
        if (lyrCount < 2 || inLyrCount < 1 || hiddensCount < 0 || outLyrCount < 1) {
            throw runtime_error(
                    "Invaild Network Construction");  // Das Error wird geworfen falls die Bedienung erfüllt ist
        }
    }
    catch (runtime_error &e) {
        cerr << e.what()
             << endl; // durch e.what wird die Fehler extrahiert. und durch cerr wird in rotige Farbe ausgegeben
        return; //Das Programm wird demnach abgebrochen
    }
    //correctAnswer.resize(outLyrCount); // wir sezten den Size des Vector mit der Anzahl der Übergebenen Outputs
    correctAnswer = (float*) malloc(outLyrCount * sizeof(float));
    //lyrList.resize(lyrCount); // Size der layer list Vektor setzen
    lyrList = (Layer**) malloc(outLyrCount * sizeof(Layer));
    /// Jetzt definieren wir den Layers mit den Input Anzahl und diese hat den Gewicht 0.
    /// Wir nutzen new um die layer dynamisch zu speichern und wenn das App automatisch aufgerufen und dadurch diese Layers gelöscht
    lyrList[0] = new Layer(inLyrCount, 0);
    /// jetzt wird der Input layer mit dem hidden layer definiert.
    //lyrList[1] = new Layer(hiddensCount, inLyrCount);
    //#pragma omp parallel for
    for (int i = 0; i < (lyrCount - 2); i++) {
        if (i == 0) {
            lyrList[1] = new Layer(hiddensCount, inLyrCount);
        }
        /// Jetzt werden die hiddens definiert in den Mittleren Feld des Verctors layers list
        if (i != 0) {
            lyrList[i + 1] = new Layer(hiddensCount, hiddensCount);
        }
    }
    /// Der letzte Element in den list beinhaltet die Output Layers und somit ist das Nezt aufgebaut
    lyrList[lyrCount - 1] = new Layer(outLyrCount, hiddensCount);
}
/// \brief Implementierung eines Destruktors diese ist dafür verantwörtlich, die Dynamische Speicher am Ende des Programmes freizugeben und dadurch die Elemente der Layers list zu löschen.
Network::~Network() {
    for (int i = 0; i < lyrCount; i++){
        /// dadurch werden die erstellte Elemente in den Layerlist freigegeben
        delete lyrList[i];
    }
}
/// \brief dadurch wird der Erste Element in den Layer list und diese ist der Input Schicht, diese wird mit einem Wert gesetzt
/// \param input_value: diese Wert wird den layerlist[0] an eine bestemmtie Position mit den Übergeben float Pixel des Bildes sezten
/// \param index ist der Positon in den Vector a von den Layer_liste[0] an dem die Pixel in float übergeben wird
void Network::setInputValue(float input_value, int index){
    lyrList[0]->a[index] = input_value;
}

void Network::findRightAnswerAndCost(int correctAnswera) {
    cost = 0.0f;
    int max = 0;
    /// wir prüfen nur bis wie viel output layer wir haben // i = 1
    for(int i = 0; i < outLyrCount; i++) {
        /// Wir suchen in den lezten Layer der die Ergebnisse des neuronalen Netz hat, falls aktivierung[max] < aktivierung[i] dann erhöhe max um 1
        /// wir bilden das Maximum
        if (lyrList[lyrCount - 1]->a[max] <
            lyrList[lyrCount - 1]->a[i]) {
            max = i;
        }
        /// falls i = richtige Antwort dann m_richtig = 1 diese 1 steht für die bestätigung dass die Antwort richtig ist
        if (i == correctAnswera) {
            correctAnswer[i] = 1.0f;
        }
            /// falls i != richtige Antwort dann m_richtig = 0 diese 0 steht für die bestätigung dass die Antwort falsch ist
        else {
            correctAnswer[i] = 0.0f;
        }
        /// pow(a, b) = a^b
        /// cost = (correctAnswer[i] - lyrList[lyrCount - 1].a[i])^2) * 0.5
        ///  Zur Quantifizierung des Modellfehlers wird eine sog. Kostenfunktion (cost function) berechnet.
        /// Die Kostenfunktion hat i.d.R. zwei Funktionsargumente: (1) den Output des Modells, o sowie (2)
        /// die tatsächlich beobachteten Daten, y. Eine typische Kostenfunktion E, die in neuronalen Netzen
        /// häufig Anwendung findet, ist der mittlere quadratische Fehler (Mean Squared Error, MSE):
        /// mittlere quadratische Fehler (Mean Squared Error, MSE):
        /// Y =  1 / (1 +  e^-(∑ ((weight * input) + bias)) ) = sigmod(∑(weight * input)+bias))
        /// E = 1/2 * ∑(Yi - Y)^2
        /// E: Kostenfunktion
        /// Yi: tatsichliche Ausgabe (richtige Ausgabe)
        /// Y: gewünschte Ausgabe (Neztwerk Ausgabe)
        cost += pow((correctAnswer[i] - lyrList[lyrCount - 1]->a[i]), 2 ) * 0.5f;
        isCorrect = 0;
        if(correctAnswer[max] == 1.0f){
            isCorrect = 1;
        }
        answer = max;
    }
}

float Network::sigmod(float x) {
    return (1 /(1 + exp(-x)));
}
float Network::dSigmoddX(float x) {
   // return 1 - ((1/ (1 + exp(-x)));
    return (1 - ((1/ (1 + exp(-x))) ));
}

void Network::applyLearned()
{
//#pragma omp parallel for
    for (int i = 1; i < lyrCount; i++)
    {

        for (int j = 0; j < lyrList[i]->neuronCount; j++)
        {
            for (int k = 0; k < lyrList[i]->WCount; k++)
            {
//#pragma omp simd
                lyrList[i]->W[j][k] += lyrList[i]->dEdW[j][k];
                lyrList[i]->dEdW[j][k] = 0.0f;
            }
//#pragma omp simd
            lyrList[i]->bias[j] += lyrList[i]->dEdB[j];
            lyrList[i]->dEdB[j] = 0.0f;
        }
    }
}


simd::simd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount) : Network(lyrCount, inLyrCount, hiddenCount,
                                                                                     outLyrCount) {

}
sisd::sisd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount) : Network(lyrCount, inLyrCount, hiddenCount,
                                                                                     outLyrCount) {

}
parallel::parallel(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount) : Network(lyrCount, inLyrCount, hiddenCount,
                                                                                     outLyrCount) {

}
parallelandsimd::parallelandsimd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount) : Network(lyrCount, inLyrCount, hiddenCount,
                                                                                     outLyrCount) {

}

void sisd::learn(float learnRate, int batchSize) {

    for(int i = 0; i < outLyrCount; i++) {
        float x = lyrList[lyrCount - 1]->z[i];
        lyrList[lyrCount - 1]->dEdA[i] = (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);
        for (int k = 0; k < hiddensCount; k++) {
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];
    }
    for (int i = (lyrCount - 2); i > 0; i--) {
        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;
            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }
            for (int k = 0; k < lyrList[i - 1]->neuronCount; k++) {

                lyrList[i]->dEdW[j][k] += -(learnRate / (float)batchSize) * lyrList[i]->dEdA[j] * lyrList[i - 1]->a[k];
            }
            lyrList[i]->dEdB[j] += -(learnRate / (float)batchSize) * lyrList[i - 1]->dEdA[j];
        }
    }
}
void sisd::think() {
    for(int i = 1; i < lyrCount; i++){
        Layer const *previous_layer = lyrList[i - 1];
        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += previous_layer->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}


void simd::learn(float learnRate, int batchSize) {

    for(int i = 0; i < outLyrCount; i++) {
        float x = lyrList[lyrCount - 1]->z[i];
        lyrList[lyrCount - 1]->dEdA[i] = (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);

        for (int k = 0; k < hiddensCount; k++) {
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];
    }
    for (int i = (lyrCount - 2); i > 0; i--) {
        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;

            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }

            for (int k = 0; k < lyrList[i - 1]->neuronCount; k++) {
                lyrList[i]->dEdW[j][k] += -(learnRate / (float)batchSize) * lyrList[i]->dEdA[j] * lyrList[i - 1]->a[k];
            }
            lyrList[i]->dEdB[j] += -(learnRate / (float)batchSize) * lyrList[i - 1]->dEdA[j];
        }
    }
}

void simd::think() {

    for(int i = 1; i < lyrCount; i++){
        Layer const *vorherige_schicht = lyrList[i - 1];

        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0

            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}



void parallel::learn(float learnRate, int batchSize) {


        for (int i = 0; i < outLyrCount; i++) {
            float x = lyrList[lyrCount - 1]->z[i];
            lyrList[lyrCount - 1]->dEdA[i] =
                    (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);
                for (int k = 0; k < hiddensCount; k++) {
                    lyrList[lyrCount - 1]->dEdW[i][k] +=
                            -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] *
                            lyrList[lyrCount - 2]->a[k];
                }
                lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i];

        }

    for (int i = (lyrCount - 2); i > 0; i--) {

        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;

            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
                 }

                for (int k = 0; k < lyrList[i - 1]->neuronCount; k++) {
                    lyrList[i]->dEdW[j][k] +=
                            -(learnRate / (float) batchSize) * lyrList[i]->dEdA[j] * lyrList[i - 1]->a[k];
                }
                lyrList[i]->dEdB[j] += -(learnRate / (float) batchSize) * lyrList[i - 1]->dEdA[j];

            }
    }
}

void parallel::think() {

    for(int i = 1; i < lyrCount; i++){
        Layer const *vorherige_schicht = lyrList[i - 1];

        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}

void parallelandsimd::learn(float learnRate, int batchSize) {

    for(int i = 0; i < outLyrCount; i++) {
        float x = lyrList[lyrCount - 1]->z[i];
        lyrList[lyrCount - 1]->dEdA[i] = (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);

        for (int k = 0; k < hiddensCount; k++) {
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];
    }
    for (int i = (lyrCount - 2); i > 0; i--) {

        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;

            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }
            for (int k = 0; k < lyrList[i - 1]->neuronCount; k++) {
                lyrList[i]->dEdW[j][k] += -(learnRate / (float)batchSize) * lyrList[i]->dEdA[j] * lyrList[i - 1]->a[k];
            }
            lyrList[i]->dEdB[j] += -(learnRate / (float)batchSize) * lyrList[i - 1]->dEdA[j];
        }
    }
}
void parallelandsimd::think() {

    for(int i = 1; i < lyrCount; i++){
        Layer const *vorherige_schicht = lyrList[i - 1];
        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}
