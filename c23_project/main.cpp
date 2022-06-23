#include "Reader.h"
#include "Network.h"
#include "UI.h"
int main() {

    UI ziffererkennung;
    Reader images, labels, testImages, testLabels;
    ziffererkennung.fileRead(images, labels, testImages, testLabels);
    cout << "1 for simd or 2 for sisd" << ":\t";
    int x = ziffererkennung.onePositiveIntFromStdin(1, 3);
    cout << endl;
    Network *network = ziffererkennung.defNetworkDeminsion(x);

    int miniBatchSize, numTests;
    float learningRate;
    ziffererkennung.inputTriningData(miniBatchSize, numTests, learningRate);
    ziffererkennung.trining(numTests, miniBatchSize, learningRate, *network, images, labels);
    std::cout << endl << "Lernphase ist vorbei!" << endl << endl;
    ziffererkennung.netzwerkResultCheck(testImages, testLabels, *network);
    return 0;
}
