#include "Reader.h"
#include "Network.h"
#include "UI.h"
int main() {
    UI ziffererkennung;
    Reader images, labels, testImages, testLabels;
    ziffererkennung.fileRead(images, labels, testImages, testLabels);

    for(int j = 0; j < 3; j++) {
        cout << "1- for sisd\n2- for simd\n3- for parallel\n4- for parallel and simd\nInput\t:" << ":\t";
        int x = ziffererkennung.onePositiveIntFromStdin(1, 3);
        cout << endl;
        for (int i = 0; i < 6; i++) {
            Network *network1 = ziffererkennung.defNetworkDeminsion(x);
            int miniBatchSize1, numTests1;
            float learningRate1;
            ziffererkennung.inputTriningData(miniBatchSize1, numTests1, learningRate1);
            ziffererkennung.trining(numTests1, miniBatchSize1, learningRate1, *network1, images, labels);
            std::cout << endl << "Lernphase ist vorbei!" << endl << endl;
         //   ziffererkennung.netzwerkResultCheck(testImages, testLabels, *network1);
        }
    }
    return 0;
}
