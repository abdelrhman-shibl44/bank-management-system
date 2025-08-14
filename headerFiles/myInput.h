#pragma once

#include <iostream>
#include <vector>
using namespace std;

namespace myInput  {
    string readString(string msg){
        string userInput = "";
        cout << msg;
        cin >> userInput;
        return userInput;
    }

}