//
// Created by sondr on 18/05/2024.
//

#include <string>
#include <iostream>
#include "carService.h"
#include "../Objects/carStuff.h"
#include "SQLiteCpp/Statement.h"
#include "../SQLiteManager.h"

using namespace std;


// Methods to manage car records

Car CarService::addCarWizard() {
    //init car
    Car car;

    //init vars
    bool VINCheck = false;
    string tempString;
    int tempInt;

    cout << "Initializing the Vehicle registration wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do{
        cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
        getline(cin, tempString);

        //Check that the tempString is valid
        if (tempString == "exit" or tempString == "Exit" or tempString == "e" or tempString == "E"){
            cout << "Exiting the Vehicle registration wizard" << endl;
            return Car("exit");
        }
        if(tempString.size() != 17){
            cout << "tempString lenght not valid" << endl;
        }else{
            VINCheck = true;
            cout << "tempString lenght valid" << endl;
        }
    } while (!VINCheck);

    car.setVIN(tempString);

    cout << "Please enter the cars brand: " << endl;
    getline(cin, tempString);
    car.setCarBrand(tempString);

    cout << "Please enter the car model: " << endl;
    getline(cin, tempString);
    car.setCarModel(tempString);

    cout << "Please enter the car type: " << endl;
    getline(cin, tempString);
    car.setCarType(tempString);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, tempString);
    car.setFuelType(tempString);

    cout << "KM on the car: " << endl;
    cin >> tempInt;
    cin.ignore();
    car.setKM(tempInt);

    cout << "Please enter the reg nr: " << endl;
    getline(cin, tempString);
    car.setRegNr(tempString);

    return car;

}
Car CarService::editCarWizard() {
    //init car
    Car car;

    //init vars
    bool VINCheck = false;
    bool VINFound = false;
    string tempString;
    int tempInt;

    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, tempString);

            //Check that the tempString is valid
            if (tempString == "exit" or tempString == "Exit" or tempString == "e" or tempString == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return Car("exit");
            }
            if(tempString.size() != 17){
                cout << "tempString lenght not valid" << endl;
            }else{
                VINCheck = true;
                cout << "tempString lenght valid" << endl;
                car.setVIN(tempString);
            }
        } while (!VINCheck);

        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");


        // Bind the values to the parameters
        query.bind(1, car.getVIN());

        if (!query.executeStep()) {
            cout << "No Vehicle with that VIN in database" << endl;
            VINCheck = false;
            // Row(s) found?
            // display the data?
            // -not needed as VIN is UID and there can't be more than 1.
        }else{
            VINFound = true;
        }
    } while (!VINFound);



    cout << "Please enter the cars brand: " << endl;
    getline(cin, tempString);
    car.setCarBrand(tempString);

    cout << "Please enter the car model: " << endl;
    getline(cin, tempString);
    car.setCarModel(tempString);

    cout << "Please enter the car type: " << endl;
    getline(cin, tempString);
    car.setCarType(tempString);

    cout << "Please enter the fuel type: " << endl;
    getline(cin, tempString);
    car.setFuelType(tempString);

    cout << "KM on the car: " << endl;
    cin >> tempInt;
    cin.ignore();
    car.setKM(tempInt);

    cout << "Please enter the reg nr: " << endl;
    getline(cin, tempString);
    car.setRegNr(tempString);


    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

    // Bind the values to the parameters
    query.bind(1, car.getVIN());

    if (!query.executeStep()) {
        cout << "No Vehicle with that VIN in database" << endl;
        VINCheck = false;
        // Row(s) found
        // You can fetch the data here if needed
    }else{
        cout << "Found vehicle with VIN: " << tempString << endl;
        cout << "proceeding with deletion." << endl;
        VINFound = true;
    }

    return car;
}
Car CarService::removeCarWizard() {
    //init car
    Car car;

    //init vars
    bool VINCheck = false;
    bool VINFound = false;
    string tempString;


    cout << "Initializing the Vehicle edit wizard..." << endl;
    cout << "Welcome!" << endl;

    //get the values
    do {
        do{
            cout << "Please insert the cars Vehicle Identification Number or 'Exit': " << endl;
            getline(cin, tempString);

            //Check that the tempString is valid
            if (tempString == "exit" or tempString == "Exit" or tempString == "e" or tempString == "E"){
                cout << "Exiting the Vehicle registration wizard" << endl;
                return Car("exit");
            }
            if(tempString.size() == 17){
                VINCheck = true;
            }else{
                cout << "tempString lenght not valid" << endl;
            }
        } while (!VINCheck);

        car.setVIN(tempString);


        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars where VIN = ?");

        // Bind the values to the parameters
        query.bind(1, car.getVIN());

        if (!query.executeStep()) {
            cout << "No Vehicle with that tempString in database" << endl;
            VINCheck = false;
            // Row(s) found
            // You can fetch the data here if needed
        }else{
            cout << "Found vehicle with tempString: " << tempString << endl;
            cout << "proceeding with deletion." << endl;
            VINFound = true;
        }
    } while (!VINFound);

    return car;
}


void CarService::addCarToDB(Car car) {

    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Cars VALUES (?, ?, ?, ?, ?, ?, ?)");

    // Bind the values to the parameters
    query.bind(1, car.getVIN());
    query.bind(2, car.getCarBrand());
    query.bind(3, car.getCarModel());
    query.bind(4, car.getCarType());
    query.bind(5, car.getFuelType());
    query.bind(6, car.getKM());
    query.bind(7, car.getRegNr());

    query.executeStep();

}
void CarService::editCarInDB(Car car) {

    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "UPDATE Cars SET CarBrand = ?, CarModel = ?, CarType = ?, FuelType = ?, KM = ?, RegNr = ? WHERE tempString = ?");

    // Bind the values to the parameters
    query.bind(7, car.getVIN());
    query.bind(1, car.getCarBrand());
    query.bind(2, car.getCarModel());
    query.bind(3, car.getCarType());
    query.bind(4, car.getFuelType());
    query.bind(5, car.getKM());
    query.bind(6, car.getRegNr());

    query.executeStep();


}
void CarService::removeCarFromDB(Car car) {

    // Prepare the INSERT query with bind parameters
    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "DELETE FROM Cars WHERE tempString = ?");
    // Bind the values to the parameters
    query.bind(1, car.getVIN());

    query.executeStep();
    cout << "Vehicle deleted." << endl;

}


//get stuff from DB
 list<Car> CarService::listAllCarsInDB() {

    list<Car> carlist;

    SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "SELECT * FROM Cars;");
    while (query.executeStep()) {
        Car car;

        car.setVIN(query.getColumn(0).getText());
        car.setCarBrand(query.getColumn(1).getText());
        car.setCarModel(query.getColumn(2).getText());
        car.setCarType(query.getColumn(3).getText());
        car.setFuelType(query.getColumn(4).getText());
        car.setKM(query.getColumn(5).getInt());
        car.setRegNr(query.getColumn(6).getText());

        carlist.push_back(car);
    }
    return list<Car>();
}

//TODO if we get a smart way to only pick cars that are not in use right now. This will be more of a IKT105 task than a IKT103
list<Car> CarService::listAllAvailableCarsInDB() {
    return list<Car>();
}
