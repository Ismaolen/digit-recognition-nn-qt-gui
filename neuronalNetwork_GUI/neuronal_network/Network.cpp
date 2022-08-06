
#include <stdexcept>
#include <iostream>
#include "Network.h"
/// \brief Implementierung eines Konstruktors. Diese Initiliziert die Membervariablen
/// über die Initilizierungsliste und setzt den Size für Membervectoren
/// \param lyrCount: diese ist die Anzahl der Layer
/// \param inLyrCount: diese ist die Anzahl der Inputs und der nutzer gibt die Anzahl der Pixel eines Bildes
/// \param hiddenCount: diese ist die Anzahl der Hiddens und hiddens ist zwischen inputs_layer und output_layer
/// \param outLyrCount: Diese ist die lezte Stufe bzw Schicht und ist die Anzahl der Outputs.  Der Nutzer gibt die Anzahl der
/// Bilder die ausgegeben werden und geprüft werden um was für ein Ziffern in dem Bild es sich handelt.

Network::Network(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount):
        lyrCount(lyrCount), inLyrCount(inLyrCount),
        hiddensCount(hiddenCount), outLyrCount(outLyrCount) {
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
/// \brief Durch diese Funktion wird die Pixels die in den a vector des lyrCount[0]
/// in den nächste a des lyrCount[1] nun wird ein Transport Vector benötigt und in
/// dem fall wird z benötigt\n
/// also wir führen folgende Operation durch:\n\n
///  z[ein Position] += (Pixsel die In den vorherigen LayerList in den Vector a gespeichert sind)* zufällige float Zahlen die in den Vector W gepeichert sind.\n\n
/// 1. Beispiel: z[0] = (erste Pixel * erste zufällige zahl) + (zweite Pixel * zweite zufällige zahl) ....\n
/// 2. Damit bilden wir die Summe aus Skalar Produkte.\n
/// 3. z[0] = ∑ i_pixel * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall 784\n
/// 4. a[i] = 1 / ( 1+ e^( (∑ pixel[i] * i_zufällige_float_Zahl)+ zufällige Zahl) )
/*
void Network::think() {
    float z;
//#pragma omp parallel for
    for(int i = 1; i < lyrCount; i++){
        Layer const *vorherige_schicht = lyrList[i - 1];  // speichern das vorherige Schicht in ein Pointer
        /// übergeben die Werte das m_aktivierug das vorherige Schicht in den nächste Schicht als Summe von Skale Produkt wie oben beschrieben
        /// Inferenz implemntierung der Aktivierungsfunktion
        ///
        /// \brief Durch diese Funktion speichern wir die Summe des Skalar Produkt in den m_transport Vector und dann übergeben diese an den a Vector weiter \n
/// Beispiel: z[0] = (erste Pixel * erste zufällige zahl) + (zweite Pixel * zweite zufällige zahl) ....\n
/// z[0] = ∑ i_pixel * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall 784\n
/// a[i] = 1/1+e^z[0]\n
/// \param vorherige_schicht beinhaltet die Information des vorherigen Schichtes und wird in zu den nächsten Schicht übergeben
///inferenz
/// https://medium.com/the-theory-of-everything/understanding-activation-functions-in-neural-networks-9491262884e0
/// Y =  1 / (1 +  e^-(∑ ((weight * input) + bias)) ) = sigmod(W * Xi)

//#pragma omp parallel for
        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
//#pragma omp simd
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                ///z[i] = ∑ pixel[i] * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall
//#pragma omp simd
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k]; /// skalar Produkt
            }
//#pragma omp simd
            lyrList[i]->z[j] += lyrList[i]->bias[j]; /// z[i] + zufällige Zahl
            /// a[i] = 1 / ( 1+ e^( (∑ pixel[i] * i_zufällige_float_Zahl)+ zufällige Zahl) )
//#pragma omp simd
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}
*/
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
/*
void Network::learn(float learnRate, int batchSize) {
    //Calculate Output Layer b2
    /// https://www.youtube.com/watch?v=fNa2wjVUHq4

    /// weiter speziefisch dE / dWi = ∑ (y - sigmod(W * X))* -sigmod(W * Xi)*(1-sigmod(W Xi))*Xi
    // y gewünschte Ausgabe
    // w ist die weight
    // x ist die Input
    /// Lernregel: Wneu = Walt + n * (y - o) . Xn
    // Xn Eingaben
    // y gewünschte Ausgabe
    // o tatsächliche Ausgabe
    // n Lernrate
    // W Gewicht das geändert bzw angepasst wird.
    /// ----------> Wneu = Walt + n * (dE / dWi)
    /// ----------> Wneu = Walt + n * ∑ (y - sigmod(W * X))* (-sigmod(W * Xi))*(1-sigmod(W Xi))*Xi
    /// ----------> Wneu = Walt + n
    /// https://www.youtube.com/watch?v=oT1qdYMzgzY&list=PLNmsVeXQZj7p-BX9gVfz24TFGyy44wM_a&index=5
    /// https://towardsdatascience.com/understanding-backpropagation-algorithm-7bb3aa2f95fd
    /// in diese Funktion wird nur diese Schritt durchgeführt n * ∑ (y - sigmod(W * X))* (-sigmod(W * Xi))*(1-sigmod(W Xi))*Xi
    /// bei applyLearned() führen wir die Anpassung Wneu = Walt + n * - ∑ (y - sigmod(W * X))* (sigmod(W * Xi))*(1-sigmod(W Xi))*Xi
    ///                                             Wneu = Walt + n * - ∑ (y - correctAnswer)* sigmod(W * Xi)*(1-sigmod(W Xi))*Xi
    /// Ausführliche Erklärung https://page.mi.fu-berlin.de/rojas/neural/chapter/K7.pdf
//#pragma omp parallel for
//#pragma omp for simd
//#pragma omp for simd
    for(int i = 0; i < outLyrCount; i++) {
        // wir multiplizieren W mit X nicht weil wir diese schon bei inferenz gemacht haben und diese ist in den Vector Z gespeichert also Z[i] = W * X[i]
        ///                                         //dCdA=(gewünschte Ausgabe - tatsichliche Antwort) * sigmod(W * Xi) * (1 - sigmod(W * Xi)) = (y - correctAnswer)* sigmod(W * Xi)*(1-sigmod(W Xi))
        float x = lyrList[lyrCount - 1]->z[i];
        lyrList[lyrCount - 1]->dEdA[i] = (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);

//#pragma omp simd
        for (int k = 0; k < hiddensCount; k++) {
            /// - n* ∑ * dCdA(innere Schicht W[j][k]) * Xi
//#pragma omp simd
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }                                               /// - n* ∑ * dCdA(äußere Schicht W[j])
//#pragma omp simd
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];

    }


    //Calculate Hidden Layers
//#pragma omp parallel for
    for (int i = (lyrCount - 2); i > 0; i--) {
        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
//#pragma omp simd
            lyrList[i]->dEdA[j] = 0.0f;

            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {
                /// wir nehemen die Ableitung dCdA aus der letzten Schicht(Output layers) und backen diese in den vorletzten Schicht und soweiter
                /// dCdA_vorletzte_Schicht += W[k][j]_letzte_Schciht * dCdA.leztze_Schicht * sigmod((W * Xi)vorletzte Schicht) * (1 - sigmod(W * Xi)(vorleztze Schicht))
//#pragma omp simd
                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }

            for (int k = 0; k < lyrList[i - 1]->neuronCount; k++) {
                //- n* ∑ * dCdA(äußere Schicht W[j])
//#pragma omp simd
                lyrList[i]->dEdW[j][k] += -(learnRate / (float)batchSize) * lyrList[i]->dEdA[j] * lyrList[i - 1]->a[k];
            }                   // - n* ∑ * dCdA(äußere Schicht W[j])
//#pragma omp simd
            lyrList[i]->dEdB[j] += -(learnRate / (float)batchSize) * lyrList[i - 1]->dEdA[j];
        }
    }

}
 */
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
/*
Network &Network::operator=(const Network &other) {


    if (this == &other) {
        return *this;
    }
    lyrCount = other.lyrCount;
    inLyrCount = other.inLyrCount;
    hiddensCount = other.hiddensCount;
    outLyrCount = other.outLyrCount;
    correctAnswer.resize(outLyrCount);
    lyrList.resize(lyrCount);
    lyrList[0] = new Layer(inLyrCount, 0);
    lyrList[1] = new Layer(hiddensCount, inLyrCount);
    for (int i = 1; i < (lyrCount - 2); i++) {
        /// Jetzt werden die hiddens definiert in den Mittleren Feld des Verctors layers list
        lyrList[i + 1] = new Layer(hiddensCount, hiddensCount);
    }
    /// Der letzte Element in den list beinhaltet die Output Layers und somit ist das Nezt aufgebaut
    lyrList[lyrCount - 1] = new Layer(outLyrCount, hiddensCount);
    return *this;

}
 */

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
#pragma omg for simd
        for (int k = 0; k < hiddensCount; k++) {
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];
    }
    for (int i = (lyrCount - 2); i > 0; i--) {
        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;
#pragma omg for simd
            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }
#pragma omg for simd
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
#pragma omg for simd
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}










void parallel::learn(float learnRate, int batchSize) {

#pragma omp parallel for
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
#pragma omp parallel for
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
#pragma omp parallel for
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
#pragma omp parallel for
    for(int i = 0; i < outLyrCount; i++) {
        float x = lyrList[lyrCount - 1]->z[i];
        lyrList[lyrCount - 1]->dEdA[i] = (lyrList[lyrCount - 1]->a[i] - correctAnswer[i]) * sigmod(x) * dSigmoddX(x);
#pragma omg for simd
        for (int k = 0; k < hiddensCount; k++) {
            lyrList[lyrCount - 1]->dEdW[i][k] += -(learnRate / (float) batchSize) * lyrList[lyrCount - 1]->dEdA[i] * lyrList[lyrCount - 2]->a[k];
        }
        lyrList[lyrCount - 1]->dEdB[i] += -(learnRate / (float)batchSize) * lyrList[lyrCount - 1]->dEdA[i];
    }
    for (int i = (lyrCount - 2); i > 0; i--) {
#pragma omp parallel for
        for (int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->dEdA[j] = 0.0f;
#pragma omg for simd
            for (int k = 0; k < lyrList[i + 1]->neuronCount; k++) {

                float  x = lyrList[i]->z[j];
                lyrList[i]->dEdA[j] += lyrList[i + 1]->W[k][j] * lyrList[i + 1]->dEdA[k] * sigmod(x) * dSigmoddX(x);
            }
#pragma omg for simd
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
#pragma omp parallel for
        for(int j = 0; j < lyrList[i]->neuronCount; j++) {
            lyrList[i]->z[j] = 0.0f; // inizielizieren den Vector mit 0
#pragma omg for simd
            for (int k = 0; k < lyrList[i]->WCount; k++) {
                lyrList[i]->z[j] += vorherige_schicht->a[k] * lyrList[i]->W[j][k];
            }
            lyrList[i]->z[j] += lyrList[i]->bias[j];
            lyrList[i]->a[j] = sigmod(lyrList[i]->z[j]);
        }
    }
}
