//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include <bitset>
#include "debugs.h"


//Used to debug strings.
void printBinary(const std::string& str) {
    std::cout << "Binary representation:" << std::endl;
    for (char c : str) {
        std::bitset<8> binary(c);
        std::cout << binary << " ";
    }
    std::cout << std::endl;
}
void printHex(const std::string& str) {
    std::cout << "Hexadecimal representation:" << std::endl;
    for (char c : str) {
        std::cout << std::hex << static_cast<int>(c) << " ";
    }
    std::cout << std::endl;
}