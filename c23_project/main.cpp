#include "Reader.h"
#include "Network.h"
#include "UI.h"
int main() {
    cout << "Welcome to our program. \n"
            "The aim of our program is to detect the handwritten digits and further to measure the running time of the different algorithms. \n"
            "Please enter the number of the following options to start the program:\n"
            "1- Measure the running time of the algorithms.\n"
            "2- detect the handwritten digits and output them accordingly. \n"
            "Your input: ";
    UI ziffererkennung;
    int runTimeordetect = ziffererkennung.onePositiveIntFromStdin(1, 2);
    cout << endl;
    if(runTimeordetect = 1) {
        Reader images, labels, testImages, testLabels;
        ziffererkennung.fileRead(images, labels, testImages, testLabels);
        for (int j = 1; j < 5; j++) {
            switch(j){
                case 1:
                    cout << "1- for sisd\n";
                    break;
                case 2:
                    cout << "2- for simd\n";
                    break;
                case 3:
                    cout << "3- for parallel\n";
                    break;
                default:
                    cout << "4- for parallel and simd\n";
                    break;
            }
            int hiddenNum = 0;
            for (int i = 0; i < 6; i++) {
                hiddenNum += 10;
                Network *network = ziffererkennung.wichConstruktor(j, )
                int miniBatchSize1 = 10, numTests1 = 60000;
                float learningRate1 = 1.0F;
                ziffererkennung.trining(numTests1, miniBatchSize1, learningRate1, *network1, images, labels, runTimeordetect, 1, j);
                cout << endl << "Lernphase ist vorbei!" << endl << endl;
                ziffererkennung.netzwerkResultCheck(testImages, testLabels, *network1);
            }
        }
    }
    if(runTimeordetect == 2){
        Reader images, labels, testImages, testLabels;
        ziffererkennung.fileRead(images, labels, testImages, testLabels);
            cout << "1- for sisd\n2- for simd\n3- for parallel\n4- for parallel and simd\nInput\t:" << ":\t";
            int x = ziffererkennung.onePositiveIntFromStdin(1, 3);
            cout << endl;
                Network *network1 = ziffererkennung.defNetworkDeminsion(x);
                int miniBatchSize1, numTests1;
                float learningRate1;
                ziffererkennung.inputTriningData(miniBatchSize1, numTests1, learningRate1);
                ziffererkennung.trining(numTests1, miniBatchSize1, learningRate1, *network1, images, labels, 2);
                std::cout << endl << "Lernphase ist vorbei!" << endl << endl;
                ziffererkennung.netzwerkResultCheck(testImages, testLabels, *network1, 1, 0);
    }
    return 0;
}
