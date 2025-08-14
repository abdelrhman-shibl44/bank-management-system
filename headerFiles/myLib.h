#pragma once

#include <iostream>
#include <vector>
using namespace std;

namespace myLib  {
    int getRandomNumber(int From, int To){
        int randNum = rand() % (To - From + 1) + From;
        return randNum;
    };

    void readNumArray(int arr[], int length = 10){
        for(int i = 0; i < length; i++){
            cout << arr[i] << endl;
        }
    }

    void readVectorArr(vector<int> arr){
        for(int i = 0; i < arr.size(); i++){
            cout << arr[i] << endl;
        }
    }
}