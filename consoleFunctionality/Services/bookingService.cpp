//
// Created by sondr on 18/05/2024.
//

#include <iostream>
#include "bookingService.h"
#include "../Helpers/helperFuncts.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"


//booking stuff
Booking BookingService::assignCarToBooking() {

    Booking booking;
    Customer customer;

    string tempString;
    int tempInt;

    cout << "Initializing the Car booking wizard..." << endl;
    cout << "Welcome!" << endl;


    cout << "Please enter the customerNr or '0' to start searching for customer: " << endl;
    cin >> tempInt;
    cin.ignore();

    if(tempInt == 0){
        customer = searchCustomer();
        if(customer.getCustomerNr() == 0){
            return Booking(0);
        }
    } else{
        customer.setCustomerNr(tempInt);
    }

    booking.setCustomer(customer.getCustomerNr());
    return booking;
}
Booking BookingService::assignCustomerToBooking(Booking booking) {

    Car car;

    string tempString;
    int tempInt;


    cout << "Please enter the VIN or '0' to start searching for Cars: " << endl;
    getline(cin, tempString);

    if(tempString == "0"){
        car = searchCar();
        if (car.getVIN() == "0"){
            return Booking(0);
        }
    }
    booking.setCar(car.getVIN());



    do{
        cout << "Please enter the Start date (YYYY-MM-DD) or '0' to set current date: " << endl;
        getline(cin, tempString);

        if(tempString == "0"){
            tempString = getDate();
        }else if(!checkDATE(tempString)){
            cout << tempString << " is an INVALID date. Please try again";
            tempString = "invalid";
        }
    }while(tempString == "invalid");

    booking.setStartDate(tempString);


    do{
        cout << "Please enter the end date (YYYY-MM-DD) or '0' to set blank date: " << endl;
        getline(cin, tempString);

        if(tempString == "0"){
            tempString = "9999-12-31";
        }else if(!checkDATE(tempString)){
            cout << tempString << " is an INVALID date. Please try again";
            tempString = "invalid";
        }
    }while(tempString == "invalid");

    booking.setStopDate(tempString);

    return booking;

}

// Unassign car to customer
Booking BookingService::unassignCarFromCustomer(){

    Booking booking;
    Car car;
    Customer customer;
    //init vars

    string tempString;
    int tempInt;

    int rentalID;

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
                return Booking(0);
            } else if (searchCriteriaSwitch == 1) {
                cout << "Searching by RentalID!" << endl;
                cin >> tempInt;
                cin.ignore();
                booking.setRentalID(tempInt);
                searchCriteria = "RentalID";
            } else if (searchCriteriaSwitch == 2) {
                cout << "Searching by Car!" << endl;
                car = searchCar();
                searchCriteria = "Car";
            } else if (searchCriteriaSwitch == 3) {
                cout << "Searching by Customer!" << endl;
                customer = searchCustomer();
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
            query.bind(1, booking.getRentalID());
        } else if (searchCriteria == "Car"){
            query.bind(1, car.getVIN());
        } else if (searchCriteria == "Customer"){
            query.bind(1, customer.getCustomerNr());
        } else{
            cout << "error, exiting the wizard..." << endl;
            return Booking(0);
        }


        string queryAnswer;
        bool searcSuccsess;

        while (query.executeStep() and !searcSuccsess) {

            booking.setRentalID(query.getColumn(0).getInt());
            booking.setCar(query.getColumn(1).getText());
            booking.setCustomer(query.getColumn(2).getInt());
            booking.setStartDate(query.getColumn(3).getText());
            booking.setStopDate(query.getColumn(4).getText());


            booking.printAttributes();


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
                return Booking(0);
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
            query.bind(2, booking.getRentalID());

            query.executeStep();

        }
    } while (checker);
    return Booking(0);
}



void BookingService::sendBookingToSystem(Booking booking){
    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Rentals (Car, Customer, Start, Stop) VALUES (?, ?, ?, ?)");

// Bind the values to the parameters
    query.bind(1, booking.getCar());
    query.bind(2, booking.getCustomer());
    query.bind(3, booking.getStartDate());
    query.bind(4, booking.getStopDate());


    query.executeStep();
}

list<Booking> BookingService::listAllBookingInDB() {

    list<Booking> bookingList;

    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Rentals;");
    while (query.executeStep()) {
        Booking booking;

        booking.setRentalID(query.getColumn(0).getInt());
        booking.setCar(query.getColumn(1).getText());
        booking.setCustomer(query.getColumn(2).getInt());
        booking.setStartDate(query.getColumn(3).getText());
        booking.setStopDate(query.getColumn(4).getText());


        bookingList.push_back(booking);

    }
    return bookingList;
}