//
// Created by ismail on 10.06.22.
//
#include <chrono>
#include <thread>
#include "UI.h"
void UI::fileRead(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels){
    /// Phase Eins Daten Lesen und in den Array FileMapV speichern.
    // Daten werden von diese Web_seite heruntergeladen: http://yann.lecun.com/exdb/mnist/
    /// Diese Datei beihaltet 60000 Bilder in dienen handgeschribene Ziffer stehen.
    /// Jedes Bild besteht aus 784 Pixel wobei die Breite und Höhe 28 Pixel beinhaltet. 28 * 28 = 784
    /// Das label Datei beinhaltet die richtigen Antworten und diese dient den Vergleich der Ergebnise des
    /// neuronalen netzes und die richtigen Ergebnissen
    string filePfad= "/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/Minist_Data/";

    string trainimagesFileString = filePfad + "train_images_idx3_ubyte";
    char * trainImagesFile = const_cast<char *>(trainimagesFileString.c_str());

    string trainLabelFileString = filePfad + "train_labels_idx1_ubyte";
    char * trainLabelFile = const_cast<char *>(trainLabelFileString.c_str());

    string testImagesFileString = filePfad + "t10k_images_idx3_ubyte";
    char * testImagesFile = const_cast<char *>(testImagesFileString.c_str());

    string testLabelsFileString = filePfad + "t10k_labels_idx1_ubyte";
    char * testLabelsFile = const_cast<char *>(testLabelsFileString.c_str());

    Reader file1(trainImagesFile),
            file2(trainLabelFile),
            file3(testImagesFile),
            file4(testLabelsFile);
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

Network* UI::defNetworkDeminsion(int x) {
    int arg1, arg2;

    std::cout << "Input number of layers (recomended 4): ";
    arg1 = onePositiveIntFromStdin( 3, 9);   //layer anzahl
    std::cout << "\nInput number of neurons per hidden layer (recomended 30): ";
    arg2 = onePositiveIntFromStdin(1, 999);
    std::cout << endl;
    switch (x){
        case 1: return new sisd(arg1, 784, arg2, 10);
        case 2: return new simd(arg1, 784, arg2, 10);
        case 3: return new parallel(arg1, 784, arg2, 10);
        default: return new parallelandsimd(arg1, 784, arg2, 10);
    }
}

void UI::inputTriningData(int& miniBatchSize, int& numTests, float& learningRate) {
    std::cout << "Input number of training images per batch (recomended: 10): ";
    miniBatchSize = onePositiveIntFromStdin(1, 999);
    std::cout << "\nInput number of training batches you want to run (recomended 1000): ";
    numTests = onePositiveIntFromStdin(1, 60000);
    std::cout << "\nInput learning rate (recomended 1): ";
    cin >> learningRate;
    std::cout << endl;
}

void UI::trining(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, const Reader images, const Reader labels, int timeOrtest, int whichfile) {
    float myBatchCost;
    float batchAccuracy;

    int imageIndex = 0;
    float thinkTime = 0.0f;
    float learnTime = 0.0f;

    for (int b = 0; b < numTests; b++) {
        myBatchCost = 0.0f;
        batchAccuracy = 0.0f;

        imageIndex++;
        int imageIndexBatch = 0;
        imageIndexBatch = imageIndex;
        for (int m = 0; m < miniBatchSize; m++) {
            /// Dadurch stzen wir den imageindex auf die nächste Bild in der For Loop
            imageIndexBatch++;
            /// Wir speichern Ein Bild in den ersten Element in den Layers index und vorallem in den vector a von den Layer Layer_list[0]. Bei jedes Schleifen Durchlauf der obige Schlife wird ein neues Bild in den Index a gespeichert. jedes Bild besteht aus 784 Ziffern wobei die Höhe und Breite 28 ist und damit 28 * 28 = 784 pixel
            /// Es ist wichtig zu wissen, dass die Zahlen in den aus 0 und eine zahl zwischen 0 und 1 steht. die Ziffern werden durch Zahlen die nicht 0 sind dar gestellt
            for (int i = 0; i < 784; i++) {
                myNetwork.setInputValue(images.getPixel(imageIndexBatch * 784 + i), i);
            }
            auto startThink = std::chrono::system_clock::now();
            myNetwork.think();
            auto endThink = std::chrono::system_clock::now();
            std::chrono::duration<float> thinkElapsed_seconds = endThink - startThink;
            thinkTime += thinkElapsed_seconds.count();

            myNetwork.findRightAnswerAndCost(labels.getLabel(imageIndexBatch));

            auto startLearn = std::chrono::system_clock::now();
            myNetwork.learn(learningRate, miniBatchSize);
            auto endLearn = std::chrono::system_clock::now();
            std::chrono::duration<float> learnElapsed_seconds = endLearn - startLearn;
            learnTime += learnElapsed_seconds.count();

            myBatchCost += myNetwork.get_Cost() / miniBatchSize;
            batchAccuracy += ((float)myNetwork.ist_richtig() / (float)miniBatchSize);
        }
        myNetwork.applyLearned();
      if(timeOrtest == 2){ // alone if we test to save time
          std::cout << "Batch : " << b + 1 << " / " << numTests << " Accuracy : " << batchAccuracy * 100 <<  "% Cost : " << myBatchCost << endl;
      }
    }
    if(timeOrtest == 2){
        std::cout << endl << "Done Training!" << endl << endl;
    }
    if(timeOrtest == 1) {
        string whichfilename[4] = {"sisd_time.txt", "simd_time.txt", "parallel_time.txt", "simd_parallel_time.txt"};
        string filePfad = "/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/graph_Laufzeit/";
        switch (whichfile) {
            case 1:
                filePfad += whichfilename[0];
                break;
            case 2:
                filePfad += whichfilename[1];
                break;
            case 3:
                filePfad += whichfilename[2];
                break;
            default:
                filePfad += whichfilename[3];
                break;
        }
        fstream file;
        file.open(filePfad, std::ios_base::app | std::ios_base::in);
        if (file.is_open()) {
            // file << thinkTime << " " << learnTime << " "<< myNetwork.getHiddenCount() << " " << learningRate << " "<< miniBatchSize;
            file << thinkTime << " " << learnTime << " " << myNetwork.getHiddenCount() << " ";
        }
        file.close();
    }

}


void UI::netzwerkResultCheck(const Reader testImages, const Reader testLabels, Network &myNetwork, int timeOrTest, int whichfile) {
    using namespace std::this_thread;
    using namespace std::chrono;

    if(timeOrTest == 2 || timeOrTest == 3) {
        sleep_until(system_clock::now() + seconds(2));
    }

    float  sumResultProzent = 0.0f;
    int numTest = 0;
    int correct(0);
    if(timeOrTest == 3) numTest = 1000; else numTest = 10000;
    for (int m = 0; m < numTest; m++)
    {
        int addNewLine = 0;
        for (int i = 0; i < 784; i++) {
            myNetwork.setInputValue(testImages.getPixel(m * 784 + i), i);
            if (timeOrTest == 2 || timeOrTest == 3) {
                addNewLine++;
                if (testImages.getPixel(m * 784 + i) == 0) {
                    cout << ". ";
                } else if (testImages.getPixel(m * 784 + i) != 0) {
                    cout << "X ";
                }
                if (addNewLine == 28) {
                    cout << endl;
                    addNewLine = 0;
                }
            }
        }
        myNetwork.think();
        myNetwork.findRightAnswerAndCost(testLabels.getLabel(m));
        correct += myNetwork.ist_richtig();
        if(timeOrTest == 1) {
            sumResultProzent = (100 * ((float) (correct) / (float) (m + 1)));
        }
        if(timeOrTest == 2 || timeOrTest == 3) {
            std::cout << endl << "Machines Answer : " << myNetwork.getAntwort() << endl;
            std::cout << endl << "Accumulated Accuracy : " << 100 * ((float) (correct) / (float) (m + 1)) << "% " << endl;
            if(timeOrTest == 2) {
                sleep_until(system_clock::now() + (seconds(1) / 10));
            }
        }
    }


    if(timeOrTest == 1) {
        string whichfilename[4] = {"sisd_time.txt","simd_time.txt" ,"parallel_time.txt", "simd_parallel_time.txt"};
        string filePfad = "/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/graph_Laufzeit/";
        switch (whichfile) {
            case 1:
                filePfad += whichfilename[0];
                break;
            case 2:
                filePfad += whichfilename[1];
                break;
            case 3:
                filePfad += whichfilename[2];
                break;
            default:
                filePfad += whichfilename[3];
                break;
        }
        fstream file;
        file.open(filePfad, std::ios_base::app | std::ios_base::in);
        if (file.is_open()) {
            file << (sumResultProzent) <<"%" << endl;
        }
        file.close();
    }
}

Network *UI::wichConstruktor(int construktorNum, int hiddenNum) {
    switch(construktorNum){
        case 1: return new sisd(4, 784, hiddenNum, 10);
        case 2: return new simd(4, 784, hiddenNum, 10);
        case 3: return new parallel(4, 784, hiddenNum, 10);
        default: return new parallelandsimd(4, 784, hiddenNum, 10);
    }
}

