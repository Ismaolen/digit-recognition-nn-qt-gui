//
// Created by ismail on 10.06.22.
//
#include <chrono>
#include <thread>
#include "UI.h"
typedef Network Nw;
typedef Reader Rd;
void UI::fileReading(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels){
    /// Phase Eins Daten Lesen und in den Array FileMapV speichern.
    // Daten werden von diese Web_seite heruntergeladen: http://yann.lecun.com/exdb/mnist/
    /// Diese Datei beihaltet 60000 Bilder in dienen handgeschribene Ziffer stehen.
    /// Jedes Bild besteht aus 784 Pixel wobei die Breite und Höhe 28 Pixel beinhaltet. 28 * 28 = 784
    /// Das label Datei beinhaltet die richtigen Antworten und diese dient den Vergleich der Ergebnise des
    /// neuronalen netzes und die richtigen Ergebnissen
    Reader file1("/home/ismail/desktop/semester3/microprozesstechnik/projekt/train-images.idx3-ubyte"),
            file2("/home/ismail/desktop/semester3/microprozesstechnik/projekt/train-labels.idx1-ubyte"),
            file3("/home/ismail/desktop/semester3/microprozesstechnik/projekt/t10k-images.idx3-ubyte"),
            file4("/home/ismail/desktop/semester3/microprozesstechnik/projekt/t10k-labels.idx1-ubyte");
    images = file1;
    labels = file2;
    testImages = file3;
    testLabels = file4;

}




int UI::onePositiveIntFromStdin( int kleineals, int groessee_als){
    int input;
    int x = 0;
    string inputstring;
    while (x == 0)
    {
        std::getline(cin, inputstring, '\n');


        try {
            if (inputstring.empty()) {
                throw invalid_argument("Bitte geben Sie eine Zahl und lassen Sie die Zeile nicht leer");
            }
            for (char i : inputstring) {
                x = 1;
                if (!isdigit(i)) {
                    string throwausgabe = "Falsche Eingabe: ";
                    throwausgabe += "\nEs d\x81rfen nur Positive Zahlen eingegeben werden\n";
                    throw invalid_argument(throwausgabe);
                }
            }
            if (fromString<int>(inputstring) > groessee_als || fromString<int>(inputstring) < kleineals) {
                string throwausgabe = "Falsche Eingabe: Bitte geben Sie nur Zahlen zwischen " + to_string(kleineals) + " und " +
                                      to_string(groessee_als);
                throw invalid_argument(throwausgabe);
            }
            if (inputstring[0] == '0') {
                string throwausgabe = "Falsche Eingabe: Bitte geben Sie nur Zahlen die große als 0 sind ";
                throw invalid_argument(throwausgabe);
            }
        }
        catch (invalid_argument &e) {
            cerr << e.what() << endl;
            x = 0;
            inputstring = "";
        }
    }
    input = fromString<int>(inputstring);
    return input;
}

void UI::definition_network_deminision(Network &mynetwork) {
    int arg1, arg2;

    std::cout << "Input number of layers (recomended 4): ";
    arg1 = onePositiveIntFromStdin( 3, 9);   //layer anzahl
    std::cout << "\nInput number of neurons per hidden layer (recomended 30): ";
    arg2 = onePositiveIntFromStdin(1, 999);
    std::cout << endl;
    Network x(arg1, 784, arg2, 10);
    mynetwork.operator=(x);
}

void UI::input_trining_data(int& miniBatchSize, int& numTests, float& learningRate) {
    std::cout << "Input number of training images per batch (recomended: 10): ";
    miniBatchSize = onePositiveIntFromStdin(1, 999);
    std::cout << "\nInput number of training batches you want to run (recomended 1000): ";
    numTests = onePositiveIntFromStdin(1, 1000);
    std::cout << "\nInput learning rate (recomended 1): ";
    learningRate = onePositiveIntFromStdin(1, 999);
    std::cout << endl;
}

void UI::triningsPhase(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, Reader images, Reader labels) {
    float myBatchCost(0.3f);

    float batchAccuracy;

    int imageIndex;

    //Start Training
    for (int b = 0; b < numTests; b++) {
        myBatchCost = 0.0f;
        batchAccuracy = 0.0f;
        for (int m = 0; m < miniBatchSize; m++) {
            /// Dadurch stzen wir den imageindex auf die nächste Bild in der For Loop
            imageIndex = b * miniBatchSize + m;
            /// Wir speichern Ein Bild in den ersten Element in den Layers index und vorallem in den vector a von den Layer Layer_list[0]. Bei jedes Schleifen Durchlauf der obige Schlife wird ein neues Bild in den Index a gespeichert. jedes Bild besteht aus 784 Ziffern wobei die Höhe und Breite 28 ist und damit 28 * 28 = 784 pixel
            /// Es ist wichtig zu wissen, dass die Zahlen in den aus 0 und eine zahl zwischen 0 und 1 steht. die Ziffern werden durch Zahlen die nicht 0 sind dar gestellt
            for (int i = 0; i < 784; i++) {
                myNetwork.set_input_Value(images.getPixel(imageIndex * 784 + i), i);

            }
            myNetwork.think();
            myNetwork.richtige_antwort_finden(labels.getLabel(imageIndex));
            myNetwork.learn_Phase(learningRate, miniBatchSize);
            myBatchCost += myNetwork.get_Cost() / miniBatchSize;
            batchAccuracy += ((float)myNetwork.ist_richtig() / (float)miniBatchSize);
        }
        myNetwork.applyLearned();
        std::cout << "Batch : " << b + 1 << " / " << numTests << " Accuracy : " << batchAccuracy * 100 <<  "% Cost : " << myBatchCost << endl;
    }
    std::cout << endl << "Done Training!" << endl << endl;

}


void UI::netzwerk_ausgabe_uberpruefen(Reader testImages, Reader testLabels, Network &myNetwork) {
    using namespace std::this_thread;
    using namespace std::chrono;
    int f = 0;
    sleep_until(system_clock::now() + seconds(2));
    int correct(0);

    for (int m = 0; m < 10000; m++)
    {
        for (int i = 0; i < 784; i++)
        {
            myNetwork.set_input_Value(testImages.getPixel(m * 784 + i), i);
            f++;
            if (testImages.getPixel(m * 784 + i) == 0){
                cout << ". ";
            }
            else if(testImages.getPixel(m * 784 + i) != 0){
                cout << "X ";
            }
            if(f == 28){
                cout << endl;
                f = 0;
            }
        }
        myNetwork.think();
        myNetwork.richtige_antwort_finden(testLabels.getLabel(m));
        correct += myNetwork.ist_richtig();
        std::cout << endl << "Machines Answer : " << myNetwork.getAntwort() << endl;
        std::cout << endl << "Accumulated Accuracy : " << 100 * ((float)(correct) / (float)(m + 1)) << "% " << endl;
        sleep_until(system_clock::now() + seconds(2));
    }
}

