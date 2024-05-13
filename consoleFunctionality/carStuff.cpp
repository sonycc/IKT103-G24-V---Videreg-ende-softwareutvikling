//
// Created by sondr on 07/05/2024.
//

#include <string>
#include <iostream>
#include "carStuff.h"
#include "SQLiteCpp/Statement.h"
#include "SQLiteManager.h"

using namespace std;

//car Class
Car::Car(std::string vin, std::string brand, std::string model, std::string type, std::string fuel, int km, std::string regNr)
        : Vin(vin), CarBrand(brand), CarModel(model), CarType(type), FuelType(fuel), KM(km), RegNr(regNr) {}

std::string Car::getVin() const { return Vin; }
std::string Car::getCarBrand() const { return CarBrand; }
std::string Car::getCarModel() const { return CarModel; }
std::string Car::getCarType() const { return CarType; }
std::string Car::getFuelType() const { return FuelType; }
int Car::getKM() const { return KM; }
std::string Car::getRegNr() const { return RegNr; }

void Car::setKM(int km) { KM = km; }

void Car::printAttributes() const {
    std::cout << "Vin: " << Vin << std::endl;
    std::cout << "Car Brand: " << CarBrand << std::endl;
    std::cout << "Car Model: " << CarModel << std::endl;
    std::cout << "Car Type: " << CarType << std::endl;
    std::cout << "Fuel Type: " << FuelType << std::endl;
    std::cout << "KM: " << KM << std::endl;
    std::cout << "Registration Number: " << RegNr << std::endl;
}



//Car stuff
void addCars() {
    //init vars
    bool VINCheck = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;
    string RegNr;

    cout << "Initializing the Vehicle registration wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do{
        cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
        getline(cin, VIN);

        //Check that the VIN is valid
        if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
            cout << "Exiting the Vehicle registration wizard" << endl;
            return;
        }
        if(VIN.size() != 17){
            cout << "VIN lenght not valid" << endl;
        }else{
            VINCheck = true;
            cout << "VIN lenght valid" << endl;
        }
    } while (!VINCheck);


    cout << "Please enter the cars brand: " << endl;
    getline(cin, CarBrand);

    cout << "Please enter the car model: " << endl;
    getline(cin, CarModel);

    cout << "Please enter the car type: " << endl;
    getline(cin, CarType);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, FuelType);

    cout << "KM on the car: " << endl;
    cin >> KM;
    cin.ignore();

    cout << "Please enter the reg nr: " << endl;
    getline(cin, RegNr);


    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Cars (VIN, CarBrand, CarModel, CarType, FuelType, KM, RegNr) VALUES (?, ?, ?, ?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, VIN);
    query.bind(2, CarBrand);
    query.bind(3, CarModel);
    query.bind(4, CarType);
    query.bind(5, FuelType);
    query.bind(6, KM);
    query.bind(7, RegNr);

    query.executeStep();
}

void editCars() {
    //init vars
    bool VINCheck = false;
    bool VINFound = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;
    string RegNR;

    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, VIN);

            //Check that the VIN is valid
            if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return;
            }
            if(VIN.size() != 17){
                cout << "VIN lenght not valid" << endl;
            }else{
                VINCheck = true;
                cout << "VIN lenght valid" << endl;
            }
        } while (!VINCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

        // Bind the values to the parameters
        query.bind(1, VIN);

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            VINCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            VINFound = true;
        }
    } while (!VINFound);



    cout << "Please enter the cars brand: " << endl;
    getline(cin, CarBrand);

    cout << "Please enter the car model: " << endl;
    getline(cin, CarModel);

    cout << "Please enter the car type: " << endl;
    getline(cin, CarType);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, FuelType);

    cout << "KM on the car: " << endl;
    cin >> KM;
    cin.ignore();

    cout << "Please enter the RegNr: " << endl;
    getline(cin, RegNR);



    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Cars SET CarBrand = ?, CarModel = ?, CarType = ?, FuelType = ?, KM = ?, RegNr = ? WHERE VIN = ?");

    // Bind the values to the parameters
    query.bind(7, VIN);
    query.bind(1, CarBrand);
    query.bind(2, CarModel);
    query.bind(3, CarType);
    query.bind(4, FuelType);
    query.bind(5, KM);
    query.bind(6, RegNR);

    query.executeStep();
}

void removeCars() {
    //init vars
    bool VINCheck = false;
    bool VINFound = false;
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;
    string RegNr;

    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, VIN);

            //Check that the VIN is valid
            if (VIN == "exit" or VIN == "Exit" or VIN == "e" or VIN == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return;
            }
            if(VIN.size() == 17){
                VINCheck = true;
            }else{
                cout << "VIN lenght not valid" << endl;
            }
        } while (!VINCheck);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

        // Bind the values to the parameters
        query.bind(1, VIN);

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            VINCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            cout << "Found vehicle with VIN: " << VIN << endl;
            cout << "proceeding with deletion." << endl;
            VINFound = true;
        }
    } while (!VINFound);




    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Cars WHERE VIN = ?");
    // Bind the values to the parameters
    query.bind(1, VIN);

    query.executeStep();
    cout << "Vehicle deleted." << endl;

}