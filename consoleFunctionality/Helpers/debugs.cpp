//
// Created by sondr on 07/05/2024.
//


#include "debugs.h"

using namespace std;


void printBinary(const string& str) {
    cout << "Binary representation:" << endl;
    for (char c : str) {
        bitset<8> binary(c);
        cout << binary << " ";
    }
    cout << endl;
}

void printHex(const string& str) {
    cout << "Hexadecimal representation:" << endl;
    for (char c : str) {
        cout << hex << static_cast<int>(c) << " ";
    }
    cout << endl;
}