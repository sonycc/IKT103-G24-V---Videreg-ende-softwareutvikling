#include <iostream>

#include "regex"
#include <string>

#include "consoleFunctionality/SQLiteManager.h"
#include "consoleFunctionality/debugs.h"
#include "consoleFunctionality/helperFuncts.h"
#include "consoleFunctionality/carStuff.h"
#include "consoleFunctionality/customerStuff.h"


using namespace std;







//booking stuff
void assignCarToCustomer() {
    //init vars
    string Car;
    int customerNr;
    string startDATE;
    string stopDATE;

    cout << "Initializing the Car booking wizard..." << endl;
    cout << "Welcome!" << endl;


    cout << "Please enter the customerNr or '0' to start searching for customer: " << endl;
    cin >> customerNr;
    cin.ignore();

    if(customerNr == 0){
        customerNr = searchCustomer();
        if(customerNr == 0){
            return;
        }
    }

    cout << "Please enter the VIN or '0' to start searching for Cars: " << endl;
    getline(cin, Car);

    if(Car == "0"){
        Car = searchCar();
        if (Car == "0"){
            return;
        }
    }



    do{
        cout << "Please enter the Start date (YYYY-MM-DD) or '0' to set current date: " << endl;
        getline(cin, startDATE);

        if(startDATE == "0"){
            startDATE = getDate();
        }else if(!checkDATE(startDATE)){
            cout << startDATE << " is an INVALID date. Please try again";
            startDATE = "invalid";
        }
    }while(startDATE == "invalid");


    do{
        cout << "Please enter the end date (YYYY-MM-DD) or '0' to set blank date: " << endl;
        getline(cin, stopDATE);

        if(stopDATE == "0"){
            stopDATE = "9999-12-31";
        }else if(!checkDATE(stopDATE)){
            cout << stopDATE << " is an INVALID date. Please try again";
            stopDATE = "invalid";
        }
    }while(startDATE == "invalid");

    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Rentals (Car, Customer, Start, Stop) VALUES (?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, Car);
    query.bind(2, customerNr);
    query.bind(3, startDATE);
    query.bind(4, stopDATE);


    query.executeStep();
}

// Unassign car to customer
void unassignCarFromCustomer(){
    //init vars

    int rentalID;
    string car;
    int customerNr;

    int searchCriteriaSwitch;
    string searchCriteria;
    string queryString;
    string searchFor;

    bool checker;


    cout << "Initializing the Car un-booking wizard..." << endl;
    cout << "Welcome!" << endl;


    do {
        do {
            cout << "Do you want to Search on?" << endl;
            cout << "1. RentalID" << endl;
            cout << "2. Car" << endl;
            cout << "3. Customer" << endl;
            cout << "4. Exit" << endl;
            cin >> searchCriteriaSwitch;
            cin.ignore();

            //Check that the VIN is valid
            if (searchCriteriaSwitch == 4) {
                cout << "Exiting the un-booking wizard..." << endl;
                return;
            } else if (searchCriteriaSwitch == 1) {
                cout << "Searching by RentalID!" << endl;
                searchCriteria = "RentalID";
            } else if (searchCriteriaSwitch == 2) {
                cout << "Searching by Car!" << endl;
                car = searchCar();
                searchCriteria = "Car";
            } else if (searchCriteriaSwitch == 3) {
                cout << "Searching by Customer!" << endl;
                customerNr = searchCustomer();
                searchCriteria = "Customer";
            } else {
                cout << "Invalid input. Try again." << endl;
                searchCriteria = "none";
            }
        } while (searchCriteria == "none");




        queryString = "SELECT * FROM Rentals WHERE " + searchCriteria + "like ?";
        // Prepare the INSERT query with bind parameters
        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), queryString);

        // Bind the values to the parameters

            if (searchCriteria == "RentalID"){
                query.bind(1, rentalID);
            } else if (searchCriteria == "Car"){
                query.bind(1, car);
            } else if (searchCriteria == "Customer"){
                query.bind(1, customerNr);
            } else{
                cout << "error, exiting the wizard..." << endl;
                return;
            }


        string queryAnswer;
        bool searcSuccsess;

        while (query.executeStep() and !searcSuccsess) {
            cout
                    << "RentalID: " << query.getColumn(0).getInt()
                    << ", Car: " << query.getColumn(1).getText()
                    << ", Customer: " << query.getColumn(2).getText()
                    << ", StartDate: " << query.getColumn(3).getText()
                    << ", StopDate: " << query.getColumn(4).getText()
                    << endl;

            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);

            if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y") {
                searcSuccsess = true;
            } else if (queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n") {
                cout << "Try again? (Y/N)" << endl;
                getline(cin, queryAnswer);
            } else {
                cout << "Unknown command, please try again" << endl;
                checker = false;
            }
        }
        if (!searcSuccsess){
            cout << "No rental found" << endl;
            cout << "Try again? (Y/N)" << endl;
            if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y") {

            } else if (queryAnswer == "No" or queryAnswer == "no" or queryAnswer == "N" or queryAnswer == "n") {
                return;
            } else {
                cout << "Unknown command, please try again" << endl;
                checker = false;
            }
        }
    } while (checker);
}




void showStatisticsCustomers() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Customers;");
    while (query.executeStep()) {
        cout
            << "ID: " << query.getColumn(0).getInt()
            << ", Name: " << query.getColumn(1).getText()
            << ", Age: " << query.getColumn(2).getText()
            << ", ClassA: " << query.getColumn(3).getText()
            << ", ClassB: " << query.getColumn(4).getText()
            << ", ClassC: " << query.getColumn(5).getText()
            << ", ClassD: " << query.getColumn(6).getText()
            << endl;
    }

}

void showStatisticsCars() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars;");
    while (query.executeStep()) {
        std::cout
                << "VIN: " << query.getColumn(0).getText()
                << ", Car Brand: " << query.getColumn(1).getText()
                << ", Car Model: " << query.getColumn(1).getText()
                << ", Car Type: " << query.getColumn(1).getText()
                << ", Fuel Type: " << query.getColumn(1).getText()
                << ", KM: " << query.getColumn(1).getInt()
                << ", RegNr: " << query.getColumn(1).getText()
                << std::endl;
    }

}

void showStatisticsActiveRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop > DATETIME('now');");
    while (query.executeStep()) {
        cout
            << "RentalID: " << query.getColumn(0).getInt()
            << ", Car: " << query.getColumn(1).getText()
            << ", Customer: " << query.getColumn(1).getText()
            << ", Start: " << query.getColumn(1).getText()
            << ", Stop: " << query.getColumn(1).getText()
        << std::endl;
    }

}

void showStatisticsCompletedRentals() {
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals WHERE start < DATETIME('now') AND stop < DATETIME('now');");
    while (query.executeStep()) {
        cout
            << "RentalID: " << query.getColumn(0).getInt()
            << ", Car: " << query.getColumn(1).getText()
            << ", Customer: " << query.getColumn(1).getText()
            << ", Start: " << query.getColumn(1).getText()
            << ", Stop: " << query.getColumn(1).getText()
        << std::endl;
    }

}

void showAllStatistics() {
    showStatisticsCustomers();
    showStatisticsCars();
    showStatisticsActiveRentals();
    showStatisticsCompletedRentals();
}


// Export all information to a file (JSON, XML or CSV)
void exportToFile() {
    // Implementation goes here
}

// Import all information from a file (JSON, XML or CSV)
void importFromFile() {
    // Implementation goes here
}

//the menu display, sanitize and return int
int mainMenu(){
    int choice;
    cout << "1. Cars" << endl;
    cout << "2. Customers" << endl;
    cout << "3. Rentals" << endl;
    cout << "4. Statistics" << endl;
    cout << "5. Export/Import" << endl;
    cout << "6. exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//5 options

int carMenu(){
    int choice;
    cout << "1. Add Car" << endl;
    cout << "2. Edit Car" << endl;
    cout << "3. Remove Car" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int customerMenu(){
    int choice;
    cout << "1. Add Customer" << endl;
    cout << "2. Edit Customer" << endl;
    cout << "3. Remove Customer" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int rentalMenu(){
    int choice;
    cout << "1. Assign car to customer" << endl;
    cout << "2. Unassign car from customer" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//3 options

int statisticsMenu(){
    int choice;
    cout << "Show statistics on:" << endl;
    cout << "1. All data" << endl;
    cout << "2. The number of customers" << endl;
    cout << "3. The number of cars" << endl;
    cout << "4. The number of active rentals" << endl;
    cout << "5. The number of completed rentals" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//4 options

int importExportMenu(){
    int choice;
    cout << "1. Import to file" << endl;
    cout << "2. Export to file" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.get();
    return choice;
}//2 options


//takes the menu int and start the correct funciton
void carMenuSwitch(int choice){
    switch (choice) {
        case 1:
            addCars();
            break;
        case 2:
            editCars();
            break;
        case 3:
            removeCars();
            break;
        case 7:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void customerMenuSwitch(int choice){
    switch (choice) {
        case 1:
            addCustomer();
            break;
        case 2:
            editCustomer();
            break;
        case 3:
            removeCustomer();
            break;
        case 4:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void rentalMenuSwitch(int choice){
    switch (choice) {
        case 1:
            assignCarToCustomer();
            break;
        case 2:
            unassignCarFromCustomer();
            break;
        case 3:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void statisticsMenuSwitch(int choice){
    switch (choice) {
        case 1:
            showAllStatistics();
            break;
        case 2:
            showStatisticsCustomers();
            break;
        case 3:
            showStatisticsCars();
            break;
        case 4:
            showStatisticsActiveRentals();
            break;
        case 5:
            showStatisticsCompletedRentals();
            break;
        case 6:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void importExportMenuSwitch(int choice){
    switch (choice) {
        case 1:
            importFromFile();
            break;
        case 2:
            exportToFile();
            break;

        case 7:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

//takes the menu int and start the correct funciton
void mainMenuSwitch(int choice){
    switch (choice) {
        case 1:
            carMenuSwitch(carMenu());
            break;
        case 2:
            customerMenuSwitch(customerMenu());
            break;
        case 3:
            rentalMenuSwitch(rentalMenu());
            break;
        case 4:
            statisticsMenuSwitch(statisticsMenu());
            break;
        case 5:
            importExportMenuSwitch(importExportMenu());
            break;
        case 6:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
    }
}

int main() {




    cout << "Hello, World!" << endl;

    int choice;

    do{
        choice = mainMenu();
        mainMenuSwitch(choice);

    } while (choice != 6);


    return 0;
}