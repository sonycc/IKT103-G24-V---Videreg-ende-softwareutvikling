//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include "carStuff.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"

using namespace std;

// Constructor
Car::Car(string vin,
         string brand,
         string model,
         string type,
         string fuel,
         int km,
         string regNr)
        : VIN(vin),
        CarBrand(brand),
        CarModel(model),
        CarType(type),
        FuelType(fuel),
        KM(km),
        RegNr(regNr) {}

// Getters
string Car::getVIN() const {
    return VIN;
}
string Car::getCarBrand() const {
    return CarBrand;
}
string Car::getCarModel() const {
    return CarModel;
}
string Car::getCarType() const {
    return CarType;
}
string Car::getFuelType() const {
    return FuelType;
}
int Car::getKM() const {
    return KM;
}
string Car::getRegNr() const {
    return RegNr;
}

// Setter
void Car::setVIN(string vin) {
    VIN = vin;
}
void Car::setCarBrand(string brand) {
    CarBrand = brand;
}
void Car::setCarModel(string model) {
    CarModel = model;
}
void Car::setCarType(string type) {
    CarType = type;
}
void Car::setFuelType(string fuel) {
    FuelType = fuel;
}
void Car::setKM(int km) {
    KM = km;
}
void Car::setRegNr(string regNr) {
    RegNr = regNr;
}

// Methods to interact with the database
//Redundant, the car service will do this instead.
void Car::getAttributesFromSQL() {
    // Implementation for retrieving attributes from a SQL database
    cout << "Getting attributes from SQL database" << endl;
}

// Method to print car attributes
void Car::printAttributes() const {
    cout <<
        "VIN: " << VIN <<
        ",Brand: " << CarBrand <<
        ",Model: " << CarModel <<
        ",Type: " << CarType <<
        ",Fuel Type: " << FuelType <<
        ",Kilometers: " << KM <<
        ",Registration Number: " << RegNr <<
    endl;
}

