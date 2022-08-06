//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//
#pragma once
#include <fstream>
#include <iostream>
#include <stdint.h>
#include <vector>
#include <QProgressBar>
using namespace std;

class Reader
{
public:

    Reader()= default;
    Reader(const char fileName[])
    {

        char c;

        ifstream infile;
        /// ios::binary stellt sicher, dass die Daten gelesen oder geschrieben werden,
        /// ohne dass neue Zeilenzeichen in und aus übersetzt werden.
        /// Mit anderen Worten: Es wird genau das geschrieben, was Sie dem Stream übergeben.
        /// ios::in ermöglicht Eingaben (Leseoperationen) aus einem Stream.
        infile.open(fileName, ios::binary | ios::in);
        if (!infile)
        {
            std::cout << "error opening output file\n";
        }
        /// In diese Funktion wird der Anzahl der Zeichen der übergebenen Datei berchnet
        /// Dies gescheht durch die funktion filesize
        /// wir wandeln die Anzahl der Zeichen zu int und weisen diese an fileSize zu
        fileSize = (int)filesize(fileName);
        /// Die C++-Funktion std::vector::resize() ändert die Größe des Vektors.
        /// n beschreibt die Übergebene size int
        /// Wenn n kleiner als die aktuelle Größe ist, werden zusätzliche Elemente zerstört.
        /// Wenn n größer als die aktuelle Containergröße ist, werden neue Elemente am Ende des Vektors eingefügt.
        /// Wenn val angegeben ist, werden die neuen Elemente mit val initialisiert.
        fileMapV.resize(fileSize);
        //fileMapV =  (char *)malloc(fileSize *sizeof( char));
        /// filesize ist die int Wert der die Size der übergeben Datei beinhaltet
        /// Die forloop geht solange durch bis die letzte Ziffer in den Datei gelesen wird
//#pragma omp simd
        for (int i = 0; i < fileSize; i++)
        {
            /// read(wo_elemente_gespeichert_werden, anzahl der zu liesende Elemente)
            /// read():Diese Funktion kopiert einfach einen Datenblock,
            /// ohne seinen Inhalt zu überprüfen oder ein Nullzeichen am Ende anzuhängen.
            infile.read(&c, 1);
            /// speichern der gelsene Buchstabe in den Vector
            fileMapV[i] = c;
        }
        /// Datei zu machen
        infile.close();
    }

/// \brief diese Bild liefert uns den Pixel des gewolltes Bildes
    /// jedes Bild ist in den fileMapV gespeichert.
    /// \param  nIndex diese Bild steht für die nzahl bei der das Nächste Bild in den fileMapV steht
    /// also Jedes Bild fängt bei einer bestimmte Stelle in den Vector
    float getPixel(int nIndex) const
    {
        /// Dataindex steht für die lücke zwischen das einer Bild und das nächste
        /// diese ist sehr wichtig zu betrachtet sonst werden immer die hälfte von zwei Bilder in einem Bild gespeichert.
        /// diese Differenz ist von den Datein abhängig bei den Datei train-images beträgt diese Lücke 16 Ziffern
        if ((nIndex + 16) >= (int)(fileMapV.size()))
        {
            return 0.0f;
        }
        /// wir speichern in a den 16 bitigen hexe zahl und das dataindex steht für die lücke die überschritten wird
        int a = fileMapV[nIndex + 16];
        /// wir dividieren den Zahl durch 255 um eine Zahl zwischen 0 und 1 zurück zu geben falls diese nicht 0 ist
        return ((float)a / 255);
    }

    /// \brief getter Funktion dataIndex = 8 für label Datei diese ist die Lücke nach den die Erste Pixel eines Bildes eines Ziffers anfängt
    /// \param nIndex die Position einer Pixel in einem Bild
    /// \return ein Zahl aus dem Lapel Datei, diese Zahl ist die richtige Antwort
    int getLabel(int nIndex) const
    {
        return fileMapV[nIndex + 8];
    }




private:
    /// pos_type wird für absolute Positionen im Stream verwendet.
    std::ifstream::pos_type filesize(const char* filename)
    {
        /// ios::ate "setzt den Positionsanzeiger des Streams beim Öffnen auf das Ende des Streams".
        /// binary: damit deuten wir dass es sich um ein binary file handelt und dadruch wird der Zeichen Bruch nicht mit eingelesen
        /// durch ate wird eine Zeiger am Ende der Datei gehängt, diese Zeiger beinhaltet der Positonen am Ende der Datei
        std::ifstream in(filename, std::ifstream::ate | std::ifstream::binary);
        /// tellg() wird verwendet, um zu wissen, wo sich der get-Zeiger(bzw. an welche Zeichen Nummer)
        /// in einer Datei befindet. und dadurch wird anzahl der Ziffer zurückgegeben
        return in.tellg();
    }
    int fileSize{};
    vector<unsigned char> fileMapV;
};

#ifndef READER_H
#define READER_H

#endif // READER_H
