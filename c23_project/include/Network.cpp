
#include <stdexcept>
#include <iostream>
#include "Network.h"
/// \brief Implementierung eines Konstruktors. Diese Initiliziert die Membervariablen
/// über die Initilizierungsliste und setzt den Size für Membervectoren
/// \param layer_anzahl: diese ist die Anzahl der Layer
/// \param anzahl_input_layer: diese ist die Anzahl der Inputs und der nutzer gibt die Anzahl der Pixel eines Bildes
/// \param anzahl_hiddens: diese ist die Anzahl der Hiddens und hiddens ist zwischen inputs_layer und output_layer
/// \param anzahl_output_layer: Diese ist die lezte Stufe bzw Schicht und ist die Anzahl der Outputs.  Der Nutzer gibt die Anzahl der
/// Bilder die ausgegeben werden und geprüft werden um was für ein Ziffern in dem Bild es sich handelt.

Network::Network(int layer_anzahl, int anzahl_input_layer, int anzahl_hiddens, int anzahl_output_layer):
        m_layer_anzahl(layer_anzahl), m_anzahl_for_input_layer(anzahl_input_layer),
        m_anzahl_hiddens(anzahl_hiddens), m_anzahl_output_layer(anzahl_output_layer) {
    // Fehler Behandlung
    try {
        if (m_layer_anzahl < 2 || m_anzahl_for_input_layer < 1 || m_anzahl_hiddens < 0 || m_anzahl_output_layer < 1) {
            throw runtime_error(
                    "Invaild Network Construction");  // Das Error wird geworfen falls die Bedienung erfüllt ist
        }
    }
    catch (runtime_error &e) {
        cerr << e.what()
             << endl; // durch e.what wird die Fehler extrahiert. und durch cerr wird in rotige Farbe ausgegeben
        return; //Das Programm wird demnach abgebrochen
    }
    m_richtige_antwort.resize(m_anzahl_output_layer); // wir sezten den Size des Vector mit der Anzahl der Übergebenen Outputs
    layer_liste.resize(m_layer_anzahl); // Size der layer list Vektor setzen
    /// Jetzt definieren wir den Layers mit den Input Anzahl und diese hat den Gewicht 0.
    /// Wir nutzen new um die layer dynamisch zu speichern und wenn das App automatisch aufgerufen und dadurch diese Layers gelöscht
    layer_liste[0] = new Layer(m_anzahl_for_input_layer, 0);
    /// jetzt wird der Input layer mit dem hidden layer definiert.
    //layer_liste[1] = new Layer(m_anzahl_hiddens, m_anzahl_for_input_layer);
    for (int i = 0; i < (m_layer_anzahl - 2); i++) {
        if (i == 0) {
            layer_liste[1] = new Layer(m_anzahl_hiddens, m_anzahl_for_input_layer);
        }
        /// Jetzt werden die hiddens definiert in den Mittleren Feld des Verctors layers list
        if (i != 0) {
            layer_liste[i + 1] = new Layer(m_anzahl_hiddens, m_anzahl_hiddens);
        }
    }
    /// Der letzte Element in den list beinhaltet die Output Layers und somit ist das Nezt aufgebaut
    layer_liste[m_layer_anzahl - 1] = new Layer(m_anzahl_output_layer, m_anzahl_hiddens);
}
/// \brief Implementierung eines Destruktors diese ist dafür verantwörtlich, die Dynamische Speicher am Ende des Programmes freizugeben und dadurch die Elemente der Layers list zu löschen.
Network::~Network() {
    for (int i = 0; i < m_layer_anzahl; i++){
        /// dadurch werden die erstellte Elemente in den Layerlist freigegeben
        delete layer_liste[i];
    }
}
/// \brief dadurch wird der Erste Element in den Layer list und diese ist der Input Schicht, diese wird mit einem Wert gesetzt
/// \param input_value: diese Wert wird den layerlist[0] an eine bestemmtie Position mit den Übergeben float Pixel des Bildes sezten
/// \param index ist der Positon in den Vector a von den Layer_liste[0] an dem die Pixel in float übergeben wird
void Network::set_input_Value(float input_value, int index){
    layer_liste[0]->m_a[index] = input_value;
}
/// \brief Durch diese Funktion wird die Pixels die in den m_a vector des m_layer_anzahl[0]
/// in den nächste m_a des m_layer_anzahl[1] nun wird ein Transport Vector benötigt und in
/// dem fall wird m_z benötigt\n
/// also wir führen folgende Operation durch:\n\n
///  m_z[ein Position] += (Pixsel die In den vorherigen LayerList in den Vector m_a gespeichert sind)* zufällige float Zahlen die in den Vector m_W gepeichert sind.\n\n
/// 1. Beispiel: m_z[0] = (erste Pixel * erste zufällige zahl) + (zweite Pixel * zweite zufällige zahl) ....\n
/// 2. Damit bilden wir die Summe aus Skalar Produkte.\n
/// 3. m_z[0] = ∑ i_pixel * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall 784\n
/// 4. m_a[i] = 1 / ( 1+ e^( (∑ pixel[i] * i_zufällige_float_Zahl)+ zufällige Zahl) )
void Network::think() {
    for(int i = 1; i < m_layer_anzahl; i++){
        Layer const *vorherige_schicht = layer_liste[i - 1];  // speichern das vorherige Schicht in ein Pointer
        /// übergeben die Werte das m_aktivierug das vorherige Schicht in den nächste Schicht als Summe von Skale Produkt wie oben beschrieben
        /// Inferenz implemntierung der Aktivierungsfunktion
        ///
        /// \brief Durch diese Funktion speichern wir die Summe des Skalar Produkt in den m_transport Vector und dann übergeben diese an den m_a Vector weiter \n
/// Beispiel: m_z[0] = (erste Pixel * erste zufällige zahl) + (zweite Pixel * zweite zufällige zahl) ....\n
/// m_z[0] = ∑ i_pixel * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall 784\n
/// m_a[i] = 1/1+e^m_z[0]\n
/// \param vorherige_schicht beinhaltet die Information des vorherigen Schichtes und wird in zu den nächsten Schicht übergeben
///inferenz
/// https://medium.com/the-theory-of-everything/understanding-activation-functions-in-neural-networks-9491262884e0
/// Y =  1 / (1 +  e^-(∑ ((weight * input) + bias)) ) = sigmod(W * Xi)
        for(int j = 0; j < layer_liste[i]->m_neuron_anzahl; j++) {
            layer_liste[i]->m_z[j] = 0.0f; // inizielizieren den Vector mit 0
            for (int k = 0; k < layer_liste[i]->m_gewicht_anzahl; k++) {
                ///m_z[i] = ∑ pixel[i] * i_zufällige_float_Zahl wobei untere Grenze n = 0 und obere Grenze ist in diesem Fall
                layer_liste[i]->m_z[j] += vorherige_schicht->m_a[k] * layer_liste[i]->m_W[j][k]; /// skalar Produkt
            }
            layer_liste[i]->m_z[j] += layer_liste[i]->m_bias[j]; /// m_z[i] + zufällige Zahl
            /// m_a[i] = 1 / ( 1+ e^( (∑ pixel[i] * i_zufällige_float_Zahl)+ zufällige Zahl) )
            layer_liste[i]->m_a[j] = 1.0f / (1 + exp(-layer_liste[i]->m_z[j]));
        }
    }
}

void Network::richtige_antwort_finden(int richtige_antwort) {
    m_kosten = 0.0f;
    int max = 0;
    /// wir prüfen nur bis wie viel output layer wir haben // i = 1
    for(int i = 0; i < m_anzahl_output_layer; i++) {
        /// Wir suchen in den lezten Layer der die Ergebnisse des neuronalen Netz hat, falls aktivierung[max] < aktivierung[i] dann erhöhe max um 1
        if (layer_liste[m_layer_anzahl - 1]->m_a[max] <
            layer_liste[m_layer_anzahl - 1]->m_a[i]) {
            max = i;
        }
        /// falls i = richtige Antwort dann m_richtig = 1 diese 1 steht für die bestätigung dass die Antwort richtig ist
        if (i == richtige_antwort) {
            m_richtige_antwort[i] = 1.0f;
        }
            /// falls i != richtige Antwort dann m_richtig = 0 diese 0 steht für die bestätigung dass die Antwort falsch ist
        else {
            m_richtige_antwort[i] = 0.0f;
        }
        /// pow(a, b) = a^b
        /// m_kosten = (m_richtige_antwort[i] - layer_liste[m_layer_anzahl - 1].m_a[i])^2) * 0.5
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
        m_kosten += pow((m_richtige_antwort[i] - layer_liste[m_layer_anzahl - 1]->m_a[i]), 2 ) * 0.5f;
        m_ist_richtig = 0;
        if(m_richtige_antwort[max] == 1.0f){
            m_ist_richtig = 1;
        }
        m_antwort = max;
    }
}
void Network::learn_Phase(float learnRate, int batchSize) {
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
    for(int i = 0; i < m_anzahl_output_layer; i++) {
        // wir multiplizieren W mit X nicht weil wir diese schon bei inferenz gemacht haben und diese ist in den Vector Z gespeichert also Z[i] = W * X[i]
        ///                                         //dCdA=(gewünschte Ausgabe - tatsichliche Antwort) * sigmod(W * Xi) * (1 - sigmod(W * Xi)) = (y - correctAnswer)* sigmod(W * Xi)*(1-sigmod(W Xi))
        layer_liste[m_layer_anzahl - 1]->m_dCdA[i] = (layer_liste[m_layer_anzahl - 1]->m_a[i] - m_richtige_antwort[i]) * (1.0f / (1 + exp(-layer_liste[m_layer_anzahl - 1]->m_z[i]))) * (1 - (1.0f / (1 + exp(-layer_liste[m_layer_anzahl - 1]->m_z[i]))));
        for (int k = 0; k < m_anzahl_hiddens; k++) {
            /// - n* ∑ * dCdA(innere Schicht W[j][k]) * Xi
            layer_liste[m_layer_anzahl - 1]->m_dCdW[i][k] += -(learnRate / (float) batchSize) * layer_liste[m_layer_anzahl - 1]->m_dCdA[i] * layer_liste[m_layer_anzahl - 2]->m_a[k];
        }                                               /// - n* ∑ * dCdA(äußere Schicht W[j])
        layer_liste[m_layer_anzahl - 1]->m_dCdB[i] += -(learnRate / (float) batchSize) * layer_liste[m_layer_anzahl - 1]->m_dCdA[i];

    }


    //Calculate Hidden Layers

    for (int i = (m_layer_anzahl - 2); i > 0; i--) {
        for (int j = 0; j < layer_liste[i]->m_neuron_anzahl; j++) {
            layer_liste[i]->m_dCdA[j] = 0.0f;

            for (int k = 0; k < layer_liste[i + 1]->m_neuron_anzahl; k++) {
                /// wir nehemen die Ableitung dCdA aus der letzten Schicht(Output layers) und backen diese in den vorletzten Schicht und soweiter
                /// dCdA_vorletzte_Schicht += W[k][j]_letzte_Schciht * dCdA.leztze_Schicht * sigmod((W * Xi)vorletzte Schicht) * (1 - sigmod(W * Xi)(vorleztze Schicht))
                layer_liste[i]->m_dCdA[j] += layer_liste[i + 1]->m_W[k][j] * layer_liste[i + 1]->m_dCdA[k] * (1.0f / (1 + exp(-layer_liste[i]->m_z[j]))) * (1 - (1.0f / (1 + exp(-layer_liste[i]->m_z[j]))));
            }

            for (int k = 0; k < layer_liste[i - 1]->m_neuron_anzahl; k++) {
                //- n* ∑ * dCdA(äußere Schicht W[j])
                layer_liste[i]->m_dCdW[j][k] += -(learnRate / (float) batchSize) * layer_liste[i]->m_dCdA[j] * layer_liste[i - 1]->m_a[k];
            }                   // - n* ∑ * dCdA(äußere Schicht W[j])
            layer_liste[i]->m_dCdB[j] += -(learnRate / (float) batchSize) * layer_liste[i - 1]->m_dCdA[j];
        }
    }

}
void Network::applyLearned()
{
    for (int i = 1; i < m_layer_anzahl; i++)
    {

        for (int j = 0; j < layer_liste[i]->m_neuron_anzahl; j++)
        {
            for (int k = 0; k < layer_liste[i]->m_gewicht_anzahl; k++)
            {
                layer_liste[i]->m_W[j][k] += layer_liste[i]->m_dCdW[j][k];
                layer_liste[i]->m_dCdW[j][k] = 0.0f;
            }
            layer_liste[i]->m_bias[j] += layer_liste[i]->m_dCdB[j];
            layer_liste[i]->m_dCdB[j] = 0.0f;
        }
    }
}

Network &Network::operator=(const Network &other) {


    if (this == &other) {
        return *this;
    }
    m_layer_anzahl = other.m_layer_anzahl;
    m_anzahl_for_input_layer = other.m_anzahl_for_input_layer;
    m_anzahl_hiddens = other.m_anzahl_hiddens;
    m_anzahl_output_layer = other.m_anzahl_output_layer;
    m_richtige_antwort.resize(m_anzahl_output_layer);
    layer_liste.resize(m_layer_anzahl);
    layer_liste[0] = new Layer(m_anzahl_for_input_layer, 0);
    layer_liste[1] = new Layer(m_anzahl_hiddens, m_anzahl_for_input_layer);
    for (int i = 1; i < (m_layer_anzahl - 2); i++) {
        /// Jetzt werden die hiddens definiert in den Mittleren Feld des Verctors layers list
        layer_liste[i + 1] = new Layer(m_anzahl_hiddens, m_anzahl_hiddens);
    }
    /// Der letzte Element in den list beinhaltet die Output Layers und somit ist das Nezt aufgebaut
    layer_liste[m_layer_anzahl - 1] = new Layer(m_anzahl_output_layer, m_anzahl_hiddens);
    return *this;

}
