//
// Created by ismail on 13.06.22.
//
//
// Created by ismail on 10.06.22.
//

#ifndef NETWORK_H
#define NETWORK_H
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
    void findRightAnswerAndCost(int correctAnswera);
    virtual void learn(float learnRate, int batchSize)=0;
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
    int getHiddenCount(){
        return hiddensCount;
    }
    //Network& operator=(const Network &other);

private:
    int inLyrCount{};
    float cost{};
    int isCorrect{};
    int answer{};
protected:
    int lyrCount{};
    //vector<Layer*> lyrList;
    Layer **lyrList;
    int outLyrCount{};
    int hiddensCount{};
    //vector<float> correctAnswer;
    float *correctAnswer;
};
class simd: public Network{
public:
     void think() override;
    simd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
    void learn(float learnRate, int batchSize) override;
};

class sisd: public Network{
public:
    void think() override;
    sisd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
    void learn(float learnRate, int batchSize) override;
};

class parallel: public Network{
public:
    void think() override;
    parallel(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
    void learn(float learnRate, int batchSize) override;
};
class parallelandsimd: public Network{
public:
    void think() override;
    parallelandsimd(int lyrCount, int inLyrCount, int hiddenCount, int outLyrCount);
    void learn(float learnRate, int batchSize) override;
};


#endif // NETWORK_H
