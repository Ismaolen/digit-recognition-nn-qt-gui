#include "pch.h"
#include <regex>

namespace gl
{
    namespace test {

/// Xor
        TEST(Network, Xor_Problem) {
            float lernRate = 10.1;
            int batchsize = 1;
            // Install Deminsionen
            Network *myNetWork = new parallel(3, 2, 9, 2);
            //Training
            for (int i = 0; i < 35; i++) {
                myNetWork->setInputValue(0, 0);
                myNetWork->setInputValue(0, 1);
                myNetWork->think();
                myNetWork->findRightAnswerAndCost(0);
                myNetWork->learn(lernRate, batchsize);
                myNetWork->applyLearned();

                myNetWork->setInputValue(0, 0);
                myNetWork->setInputValue(1, 1);
                myNetWork->think();
                myNetWork->findRightAnswerAndCost(1);
                myNetWork->learn(lernRate, batchsize);
                myNetWork->applyLearned();

                myNetWork->setInputValue(1, 0);
                myNetWork->setInputValue(0, 1);
                myNetWork->think();
                myNetWork->findRightAnswerAndCost(1);
                myNetWork->learn(lernRate, batchsize);
                myNetWork->applyLearned();

                myNetWork->setInputValue(1, 0);
                myNetWork->setInputValue(1, 1);
                myNetWork->think();
                myNetWork->findRightAnswerAndCost(0);
                myNetWork->learn(lernRate, batchsize);
                myNetWork->applyLearned();
            }
            // Results check
            myNetWork->setInputValue(1, 0);
            myNetWork->setInputValue(0, 1);
            myNetWork->think();
            myNetWork->findRightAnswerAndCost(1);
            EXPECT_EQ(myNetWork->getAntwort() , 1);

            myNetWork->setInputValue(0, 0);
            myNetWork->setInputValue(1, 1);
            myNetWork->think();
            myNetWork->findRightAnswerAndCost(1);
            EXPECT_EQ(myNetWork->getAntwort() , 1);

            myNetWork->setInputValue(1, 0);
            myNetWork->setInputValue(1, 1);
            myNetWork->think();
            myNetWork->findRightAnswerAndCost(0);
            EXPECT_EQ(myNetWork->getAntwort() , 0);

            myNetWork->setInputValue(0, 0);
            myNetWork->setInputValue(0, 1);
            myNetWork->think();
            myNetWork->findRightAnswerAndCost(0);
            EXPECT_EQ(myNetWork->getAntwort() , 0);
        }
    }
}