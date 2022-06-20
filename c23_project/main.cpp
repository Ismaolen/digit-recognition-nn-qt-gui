#include "Reader.h"
#include "Network.h"
#include "UI.h"
#include <chrono>
#include <thread>



int main() {

    UI ziffererkennung;
    Reader images, labels, testImages, testLabels;
    ziffererkennung.fileReading(images, labels, testImages,  testLabels);
    Network network;
    ziffererkennung.definition_network_deminision(network);
    int miniBatchSize, numTests;
    float learningRate;
    ziffererkennung.input_trining_data(miniBatchSize,  numTests,  learningRate);
    ziffererkennung.triningsPhase( numTests,  miniBatchSize,  learningRate,  network,  images,  labels);


    std::cout << endl << "Lernphase ist vorbei!" << endl << endl;

    //=======================================================================================================================================================================================
    ziffererkennung.netzwerk_ausgabe_uberpruefen( testImages, testLabels, network);



    return 0;
}
