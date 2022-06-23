//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//
#pragma once
#include <cmath>
#include <vector>
#include "Layer.h"
using namespace std;
using std::cout;
using std::endl;
using std::boolalpha;
class Network
{
public:
    Network()= default;
    Network(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
    ~Network();
    void setInputValue(float input_value, int index);
    virtual void think()=0;
    float sigmod(float x);
    float dSigmoddX(float x);
    void findRightAnswerAndCost(int richtige_antwort);
    void learn(float learnRate, int batchSize);
    void applyLearned();
    float get_Cost()
    {
        return cost;
    }
    int ist_richtig(){
        return isCorrect;
    }
    int getAntwort(){
        return answer;
    }

    Network& operator=(const Network &other);

private:
    int inLyrCount{};
    int outLyrCount{};
    int hiddensCount{};
    vector<float> correctAnswer;
    float cost{};
    bool isCorrect{};
    int answer{};
protected:
    int lyrCount{};
    vector<Layer*> lyrList;
};
class simd: public Network{
public:
     void think() override;
    simd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
};

class sisd: public Network{
public:
    void think() override;
    sisd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
};
#ifndef C23_PROJECT_NETWORK_H
#define C23_PROJECT_NETWORK_H

#endif //C23_PROJECT_NETWORK_H
