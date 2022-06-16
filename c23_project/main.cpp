#include "Reader.h"
#include "Network.h"
#include "UI.h"
#include <chrono>
#include <thread>



int main() {
/*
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
    */
//



/// Xor
    int miniBatchSize = 1;
    float myBatchCost = 0.3f;
    miniBatchSize = 4;
    float batchAccuracy = 0.0f;
    float lernRate = 10.1;
    int batchsize = 1;
Network myNetWork(3, 2, 9, 2);
    for(int i = 0; i < 35; i++) {
        myBatchCost = 0.0f;
        batchAccuracy = 0.0f;
        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(0, 1);

        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        myNetWork.learn_Phase(lernRate, batchsize);
        myBatchCost += myNetWork.get_Cost() / miniBatchSize;
        batchAccuracy += ((float)myNetWork.ist_richtig() / (float)miniBatchSize);
       myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(lernRate, batchsize);
        myBatchCost += myNetWork.get_Cost() / miniBatchSize;
        batchAccuracy += ((float)myNetWork.ist_richtig() / (float)miniBatchSize);
       myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(lernRate, batchsize);
        myBatchCost += myNetWork.get_Cost() / miniBatchSize;
        batchAccuracy += ((float)myNetWork.ist_richtig() / (float)miniBatchSize);
        myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;



        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        myNetWork.learn_Phase(lernRate, batchsize);
        myBatchCost += myNetWork.get_Cost() / miniBatchSize;
        batchAccuracy += ((float)myNetWork.ist_richtig() / (float)miniBatchSize);
        myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;
        std::cout << "Accuracy : " << batchAccuracy * 100 <<  "% Cost : " << myBatchCost << endl;

        cout << endl << "Lernnummer:" << i << endl;
    }

        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(0, 1);

        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        std::cout << endl << "\nMachines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(1, 1);

        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.think();
    myNetWork.richtige_antwort_finden(0);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.think();
    myNetWork.richtige_antwort_finden(0);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

    return 0;
}
