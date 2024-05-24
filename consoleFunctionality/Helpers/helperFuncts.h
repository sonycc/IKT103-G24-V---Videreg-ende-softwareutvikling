//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_HELPERFUNCTS_H
#define PROSJEKT_HELPERFUNCTS_H

//Various functions that is/can be used multiple places

#include "../Objects/customerStuff.h"
#include "../Objects/carStuff.h"
#include <string>
#include <ctime>
#include <iostream>
#include <regex>
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"

using namespace std;

//Used to get the current date. Outputs it as a SQL-compliant "YYYY-MM-DD" string
string getDate();

//Used to verify that user-input is affirming to the SQL "YYYY-MM-DD" compliance
bool checkDATE(const string& date);


//Used to search for the customerNr based on all the various coulombs in Tbl_Customer
Customer searchCustomer();

//Used to search for the car VIN based on all the various coulombs in Tbl_Car
Car searchCar();


#endif //PROSJEKT_HELPERFUNCTS_H
