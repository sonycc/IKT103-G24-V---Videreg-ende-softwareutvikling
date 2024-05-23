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
    return StartDate;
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

void Booking::printAttributes() const {
    cout
        << "RentalID: "     << RentalID
        << ", Car: "        << Car
        << ", Customer: "   << Customer
        << ", StartDate: "  << StartDate
        << ", StopDate: "   << StopDate
    << endl;

};


