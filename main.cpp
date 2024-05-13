#include <iostream>
#include "regex"
#include "consoleFunctionality/menuStuff.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

int main() {
    cout << "Hello, World!" << endl;
    int choice;
    do{
        choice = mainMenu();
        mainMenuSwitch(choice);
    } while (choice != 6);
    return 0;
}