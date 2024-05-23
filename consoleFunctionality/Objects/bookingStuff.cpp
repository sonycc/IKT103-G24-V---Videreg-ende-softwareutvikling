//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include "bookingStuff.h"
#include "../Helpers/helperFuncts.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"


using namespace std;

Booking::Booking(int rentalID,
                 string car,
                 int customer,
                 string startDate,
                 string stopDate)
                :
                RentalID(rentalID),
                Car(),
                Customer(),
                StartDate(),
                StopDate(){}


                //Getters
int Booking::getRentalID() const {
    return RentalID;
}

string Booking::getCar() const {
    return Car;
}

int Booking::getCustomer() const {
    return Customer;
}

string Booking::getStartDate() const {
    return StartDate);
}

string Booking::getStopDate() const {
    return StopDate;
}


//Setters
void Booking::setRentalID(int rentalID) {
    RentalID = rentalID;
}

void Booking::setCar(string car) {
    Car = car;
}

void Booking::setCustomer(int customer) {
    Customer = customer;
}

void Booking::setStartDate(string startDate) {
    StartDate = startDate;
}

void Booking::setStopDate(string stopDate) {
    StopDate = stopDate;
}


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

        //could have been offloaded to menu.h
        do {
            cout << "Do you want to Search on?" << endl;
            cout << "1. RentalID" << endl;
            cout << "2. Car" << endl;
            cout << "3. Customer" << endl;
            cout << "4. Exit" << endl;
            cin >> searchCriteriaSwitch;
            cin.ignore();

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



        if(searchCriteria == "Car"){
            queryString = "SELECT * FROM Rentals WHERE " + searchCriteria + "like ?";
        }else{
            queryString = "SELECT * FROM Rentals WHERE " + searchCriteria + "= ?";
        }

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
                << "RentalID: "     << query.getColumn(0).getInt()
                << ", Car: "        << query.getColumn(1).getText()
                << ", Customer: "   << query.getColumn(2).getText()
                << ", StartDate: "  << query.getColumn(3).getText()
                << ", StopDate: "   << query.getColumn(4).getText()
            << endl;

            cout << "is this correct? (Y/N)" << endl;
            getline(cin, queryAnswer);

            if (queryAnswer == "Yes" or queryAnswer == "yes" or queryAnswer == "Y" or queryAnswer == "y") {
                searcSuccsess = true;
                rentalID = query.getColumn(0).getInt();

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
        else{
            cout << "Ending the rental period" << endl;
            queryString = "UPDATE Rentals SET STOP = ? WHERE RentalID = ?;";

            SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), queryString);
            query.bind(1, getDate());
            query.bind(2, rentalID);

            query.executeStep();



        }
    } while (checker);
}
