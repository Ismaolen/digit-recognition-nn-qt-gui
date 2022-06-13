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
/// Xor
// https://dev.to/jbahire/demystifying-the-xor-problem-1blk#:~:text=The%20XOR%2C%20or%20%E2%80%9Cexclusive%20or,value%20if%20they%20are%20equal.
    Network myNetWork(3, 3, 1, 4);
    for(int i = 0; i < 2; i++) {
        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        myNetWork.learn_Phase(1, 1);
       /// myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
        //myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
       // myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        myNetWork.learn_Phase(1, 1);
        myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;
        std::cout << endl << endl;
    }
    for(int i = 0; i < 2; i++) {
        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(0, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(0);
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;
    }
/* https://de.wikipedia.org/wiki/K%C3%BCnstliches_Neuron
    Network myNetWork(3, 3, 2, 4);
    for(int i = 0; i < 2; i++) {
        myNetWork.set_input_Value(-1, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(0, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
        //myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(-1, 0);
        myNetWork.set_input_Value(0, 1);
        myNetWork.set_input_Value(-1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
        //myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


        myNetWork.set_input_Value(-1, 0);
        myNetWork.set_input_Value(-1, 1);
        myNetWork.set_input_Value(0, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
        //myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

        myNetWork.set_input_Value(1, 0);
        myNetWork.set_input_Value(1, 1);
        myNetWork.set_input_Value(1, 2);
        myNetWork.think();
        myNetWork.richtige_antwort_finden(1);
        myNetWork.learn_Phase(1, 1);
        myNetWork.applyLearned();
        std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;
    }

    myNetWork.set_input_Value(-1, 0);
    myNetWork.set_input_Value(0, 1);
    myNetWork.set_input_Value(0, 2);
    myNetWork.think();
    myNetWork.richtige_antwort_finden(1);
    std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


    myNetWork.set_input_Value(-1, 0);
    myNetWork.set_input_Value(0, 1);
    myNetWork.set_input_Value(-1, 2);
    myNetWork.think();
    myNetWork.richtige_antwort_finden(1);
    std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;


    myNetWork.set_input_Value(-1, 0);
    myNetWork.set_input_Value(-1, 1);
    myNetWork.set_input_Value(0, 2);
    myNetWork.think();
    myNetWork.richtige_antwort_finden(1);
    std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;

    myNetWork.set_input_Value(1, 0);
    myNetWork.set_input_Value(1, 1);
    myNetWork.set_input_Value(1, 2);
    myNetWork.think();
    myNetWork.richtige_antwort_finden(1);
    std::cout << endl << "Machines Answer : " << myNetWork.getAntwort() << endl;
*/
    return 0;
}
