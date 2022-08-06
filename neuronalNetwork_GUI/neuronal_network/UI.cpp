//
// Created by ismail on 10.06.22.
//
#include <chrono>
#include <thread>
#include <unistd.h>
#include "UI.h"
#include "ui_progressloading.h"
#include <qapplication.h>

typedef Network Nw;
typedef Reader Rd;
void UI::fileRead(Reader& images, Reader &labels, Reader & testImages, Reader &testLabels){
    /// Phase Eins Daten Lesen und in den Array FileMapV speichern.
    // Daten werden von diese Web_seite heruntergeladen: http://yann.lecun.com/exdb/mnist/
    /// Diese Datei beihaltet 60000 Bilder in dienen handgeschribene Ziffer stehen.
    /// Jedes Bild besteht aus 784 Pixel wobei die Breite und Höhe 28 Pixel beinhaltet. 28 * 28 = 784
    /// Das label Datei beinhaltet die richtigen Antworten und diese dient den Vergleich der Ergebnise des
    /// neuronalen netzes und die richtigen Ergebnissen

    Reader file1("/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/neuronalNetwork_GUI/neuronal_network/Minist_Data/train_images_idx3_ubyte"),
           file2("/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/neuronalNetwork_GUI/neuronal_network/Minist_Data/train_labels_idx1_ubyte"),
           file3("/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/neuronalNetwork_GUI/neuronal_network/Minist_Data/t10k_images_idx3_ubyte"),
           file4("/home/ismail/Desktop/ziffererkennung_ismail_2022_ss/neuronalNetwork_GUI/neuronal_network/Minist_Data/t10k_labels_idx1_ubyte");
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

Network* UI::defNetworkDeminsion(int x, int arg) {
    switch (x){
        case 1: return new sisd(4, 784, arg, 10);
        case 2: return new simd(4, 784, arg, 10);
        case 3: return new parallel(4, 784, arg, 10);
        default: return new parallelandsimd(4, 784, arg, 10);
    }
}



void UI::trining(int numTests, int miniBatchSize, float learningRate, Network& myNetwork, Reader images, Reader labels, int &progresValue, ProgressLoading * progress) {
    float myBatchCost(0.3f);
    float batchAccuracy;

    int imageIndex = 0;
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
            myNetwork.think();
            myNetwork.findRightAnswerAndCost(labels.getLabel(imageIndexBatch));

            myNetwork.learn(learningRate, miniBatchSize);


            myBatchCost += myNetwork.get_Cost() / miniBatchSize;
            batchAccuracy += ((float)myNetwork.ist_richtig() / (float)miniBatchSize);
        }
        myNetwork.applyLearned();
        /*if(f == 24){
            label->clear();
            label->text().clear();
            f=0;
        }*/
        progress->ui->triningDataTextBrowser->append("Batch : " + QString::number(b +1) + " / " + QString::number(numTests) + " Accuracy : " + QString::number(batchAccuracy* 100) + "% Cost : " + QString::number(myBatchCost)+ "\n");
        progress->ui->progressLoading->setValue(progresValue++); //to set Progressbar
        qApp->processEvents(); //to update Progressbar
        usleep(30000);

    }


}


void UI::netzwerkResultCheck(Reader testImages, Reader testLabels, Network &myNetwork, int whichfile, int timeOrTest) {
    using namespace std::this_thread;
    using namespace std::chrono;
    int f = 0;
    if(timeOrTest == 2) {
        sleep_until(system_clock::now() + seconds(2));
    }

    float  sumResultProzent = 0.0f;

    int correct(0);
//#pragma omp parallel for
    //for (int m = 0; m < 10000; m++)
    for (int m = 0; m < 10000; m++)
    {
        for (int i = 0; i < 784; i++) {
            myNetwork.setInputValue(testImages.getPixel(m * 784 + i), i);
            if (timeOrTest == 2) {
                f++;
                if (testImages.getPixel(m * 784 + i) == 0) {
                    cout << ". ";
                } else if (testImages.getPixel(m * 784 + i) != 0) {
                    cout << "X ";
                }
                if (f == 28) {
                    cout << endl;
                    f = 0;
                }
            }
        }
        myNetwork.think();
        myNetwork.findRightAnswerAndCost(testLabels.getLabel(m));
        correct += myNetwork.ist_richtig();
        if(timeOrTest == 1) {
            sumResultProzent = (100 * ((float) (correct) / (float) (m + 1)));
        }
        if(timeOrTest == 2) {
            std::cout << endl << "Machines Answer : " << myNetwork.getAntwort() << endl;
            std::cout << endl << "Accumulated Accuracy : " << 100 * ((float) (correct) / (float) (m + 1)) << "% " << endl;
            sleep_until(system_clock::now() + seconds(1));
        }
    }


    if(timeOrTest == 1) {
        string whichfilename[4] = {"sisd_time.txt","simd_time.txt" ,"parallel_time.txt", "simd_parallel_time.txt"};
        string filePfad = "/home/ismail/Schreibtisch/Semester 3/9_Microprozesstechnik/ziffererkennung_ismail_2022_ss/graph_Laufzeit/";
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
            file << " sumOfResult= " << (sumResultProzent) <<"%" << endl;
        }
        file.close();
    }
}

