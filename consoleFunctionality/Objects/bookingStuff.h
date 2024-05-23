//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_BOOKINGSTUFF_H
#define PROSJEKT_BOOKINGSTUFF_H

#include <string> // I don't know why this file suddenly needed to include string when the other ones don't


using namespace std;

class Booking{
private:
    int RentalID;
    string Car;
    int Customer;
    string StartDate;
    string StopDate;


public:
    Booking(
        int rentalID = -1,
        string car = "",
        int customer = -1,
        string startDate = "",
        string stopDate = ""
        );

    //getters
    int getRentalID() const;
    string getCar() const;
    int getCustomer() const;
    string getStartDate() const;
    string getStopDate() const;

    //setters
    void setRentalID(int rentalID = -1);
    void setCar(string car = "");
    void setCustomer(int customer = -1);
    void setStartDate(string startDate = "");
    void setStopDate(string stopDate = "");

};



void assignCarToCustomer();
void unassignCarFromCustomer();

#endif //PROSJEKT_BOOKINGSTUFF_H
