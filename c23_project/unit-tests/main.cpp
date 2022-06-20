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
            Network myNetWork(3, 2, 9, 2);
            //Training
            for (int i = 0; i < 35; i++) {
                myNetWork.set_input_Value(0, 0);
                myNetWork.set_input_Value(0, 1);
                myNetWork.think();
                myNetWork.richtige_antwort_finden(0);
                myNetWork.learn_Phase(lernRate, batchsize);
                myNetWork.applyLearned();

                myNetWork.set_input_Value(0, 0);
                myNetWork.set_input_Value(1, 1);
                myNetWork.think();
                myNetWork.richtige_antwort_finden(1);
                myNetWork.learn_Phase(lernRate, batchsize);
                myNetWork.applyLearned();

                myNetWork.set_input_Value(1, 0);
                myNetWork.set_input_Value(0, 1);
                myNetWork.think();
                myNetWork.richtige_antwort_finden(1);
                myNetWork.learn_Phase(lernRate, batchsize);
                myNetWork.applyLearned();

                myNetWork.set_input_Value(1, 0);
                myNetWork.set_input_Value(1, 1);
                myNetWork.think();
                myNetWork.richtige_antwort_finden(0);
                myNetWork.learn_Phase(lernRate, batchsize);
                myNetWork.applyLearned();
            }
        // Results check
            myNetWork.set_input_Value(1, 0);
            myNetWork.set_input_Value(0, 1);
            myNetWork.think();
            myNetWork.richtige_antwort_finden(1);
            EXPECT_EQ(myNetWork.getAntwort() , 1);

            myNetWork.set_input_Value(0, 0);
            myNetWork.set_input_Value(1, 1);
            myNetWork.think();
            myNetWork.richtige_antwort_finden(1);
            EXPECT_EQ(myNetWork.getAntwort() , 1);

            myNetWork.set_input_Value(1, 0);
            myNetWork.set_input_Value(1, 1);
            myNetWork.think();
            myNetWork.richtige_antwort_finden(0);
            EXPECT_EQ(myNetWork.getAntwort() , 0);

            myNetWork.set_input_Value(0, 0);
            myNetWork.set_input_Value(0, 1);
            myNetWork.think();
            myNetWork.richtige_antwort_finden(0);
            EXPECT_EQ(myNetWork.getAntwort() , 0);

        }
    }

}