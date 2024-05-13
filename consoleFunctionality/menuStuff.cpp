//
// Created by sondr on 07/05/2024.
//

#include <iostream>
#include "menuStuff.h"
#include "carStuff.h"
#include "customerStuff.h"
#include "bookingStuff.h"
#include "infoDisplayment.h"
#include "importExportStuff.h"

using namespace std;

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
    cout << "1. Import from file" << endl;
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
        case 4:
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
        case 3:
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