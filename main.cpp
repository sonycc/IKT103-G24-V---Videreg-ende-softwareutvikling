#include <iostream>

#include "regex"
#include <string>

#include "consoleFunctionality/SQLiteManager.h"
#include "consoleFunctionality/debugs.h"
#include "consoleFunctionality/helperFuncts.h"
#include "consoleFunctionality/carStuff.h"
#include "consoleFunctionality/customerStuff.h"
#include "consoleFunctionality/bookingStuff.h"
#include "consoleFunctionality/importExportStuff.h"
#include "consoleFunctionality/menuStuff.h"

#include "json.hpp"

using json = nlohmann::json;


using namespace std;

int main() {
    exportToFile();
    //importFromFile();
    cout << "Hello, World!" << endl;

    return 0;

    int choice;
    do{
        choice = mainMenu();
        mainMenuSwitch(choice);
    } while (choice != 6);
    return 0;
}