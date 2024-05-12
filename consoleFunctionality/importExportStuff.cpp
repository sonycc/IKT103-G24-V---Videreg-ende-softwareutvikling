//
// Created by arne on 08/05/2024.
//

#include <iostream>
#include <vector>
#include <fstream>

#include <sqlite3.h>

#include "importExportStuff.h"
#include "carStuff.h"

#include "../json.hpp"
#include "SQLiteManager.h"

using json = nlohmann::json;

using namespace std;


using json = nlohmann::json;

json queryToJson(const string& dbFilename, const string& query) {
    sqlite3* db;
    sqlite3_stmt* stmt;
    json result;
    if (sqlite3_open(dbFilename.c_str(), &db) == SQLITE_OK) {
        if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                json record;
                for (int i = 0; i < sqlite3_column_count(stmt); ++i) {
                    const char* value = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
                    if (value) {
                        record[sqlite3_column_name(stmt, i)] = value;
                    } else {
                        record[sqlite3_column_name(stmt, i)] = nullptr;
                    }
                }
                result.push_back(record);
            }
            sqlite3_finalize(stmt);
        } else {
            cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << endl;
        }
        sqlite3_close(db);
    } else {
        cerr << "Cannot open database: " << sqlite3_errmsg(db) << endl;
    }
    return result;
}

// write JSON data to a file
void writeToJsonFile(const json& jsonData, const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        file << jsonData.dump(4);
        file.close();
    } else {
        cerr << "Could not open file " << filename << " for writing.\n";
    }
}

json readFromJsonFile(const string& filename) {
    ifstream file(filename);
    json jsonData;

    if (file.is_open()) {
        file >> jsonData;
        file.close();
    } else {
        cerr << "Could not open file " << filename << " for reading.\n";
    }

    return jsonData;
}


void exportToFile() {
    const string RentalCompany = "C:\\Users\\sondr\\IKT103G24V\\prosjekt\\RentalCompany_DB.sqlite";

    json cars = queryToJson(RentalCompany, "SELECT * FROM Cars");
    json customers = queryToJson(RentalCompany, "SELECT * FROM Customers");
    json rentals = queryToJson(RentalCompany, "SELECT * FROM Rentals");

    json combinedData;
    combinedData["cars"] = cars;
    combinedData["customers"] = customers;
    combinedData["rentals"] = rentals;

    cout << "Please give the export file a name (no file extension): " << endl;

    string filename;
    getline(cin, filename);
    filename = filename + ".json";

    writeToJsonFile(combinedData, filename);



    cout << "Data exported successfully to JSON files." << endl;
}



void importCarFromFile() {

    const string dbFile = "C:\\Users\\sondr\\IKT103G24V\\prosjekt\\RentalCompany_DB.sqlite";
    const string& jsonFile = "cars.json";


    cout << "Please give the export file a name (no file extension): " << endl;

    string filename;
    getline(cin, filename);
    filename = filename + ".json";

    json jsonData = readFromJsonFile(filename);




    try {
        // Open SQLite database
        SQLite::Database db(dbFile, SQLite::OPEN_READWRITE); // Replace "your_database.db" with your actual database filename

        // Prepare insert statement
        SQLite::Statement query(db, "INSERT INTO Cars VALUES (?, ?, ?, ?, ?, ?, ?);");

        // Bind parameters and execute insert statements
        for (auto& car : jsonData) {

            cout << "TEST1." << endl;
            cout << stoi(car["VIN"].get<string>()) << endl;
            cout << "TEST2." << endl;
            cout << "Vin." << endl;
            query.bind(1, car["VIN"].get<string>());
            cout << "Brand." << endl;
            query.bind(2, car["CarBrand"].get<string>());
            cout << "Model." << endl;
            query.bind(3, car["CarModel"].get<string>());
            cout << "Type." << endl;
            query.bind(4, car["CarType"].get<string>());
            cout << "Fuel." << endl;
            query.bind(5, car["FuelType"].get<string>());
            cout << "KM." << endl;
            query.bind(6, stoi(car["KM"].get<string>()));
            cout << "RegNr." << endl;
            query.bind(7, car["RegNr"].get<string>());

            query.exec();
            query.reset(); // Reset the query for the next iteration
            cout << "Data imported successfully." << endl;

        }
    } catch (exception& e) {
        cerr << "Exception caught 3737: " << e.what() << endl;
        return;
    }

    cout << "Data imported successfully." << endl;

}
void importCostumersFromFile() {

    const string dbFile = "C:\\Users\\sondr\\IKT103G24V\\prosjekt\\RentalCompany_DB.sqlite";
    const string& jsonFile = "costumers.json";


    ifstream file("data.json");
    if (!file.is_open()) {
        cerr << "Failed to open JSON file." << endl;
        return;
    }

    // Read JSON content from file
    json jsonData;
    file >> jsonData;
    file.close();

    try {
        // Open SQLite database
        SQLite::Database db("your_database.db", SQLite::OPEN_READWRITE); // Replace "your_database.db" with your actual database filename

        // Prepare insert statement
        SQLite::Statement query(db, "INSERT INTO YourTableName (CarBrand, CarModel, CarType, FuelType, KM, RegNr, VIN) VALUES (?, ?, ?, ?, ?, ?, ?);");

        // Bind parameters and execute insert statements
        for (auto& costumer : jsonData) {
            SQLite::Statement query(db, "INSERT INTO Customers (id, name, contact_number, email) VALUES (?, ?, ?, ?)");
            query.bind(1, costumer["id"].get<int>());
            query.bind(2, costumer["name"].get<string>());
            query.bind(3, costumer["contact_number"].get<string>());
            query.bind(4, costumer["email"].get<string>());

            query.exec();
            query.reset(); // Reset the query for the next iteration
        }
    } catch (exception& e) {
        cerr << "Exception caught: " << e.what() << endl;
        return;
    }


    cout << "Data imported successfully." << endl;

}
void importRentalsFromFile() {

    const string dbFile = "C:\\Users\\sondr\\IKT103G24V\\prosjekt\\RentalCompany_DB.sqlite";
    const string& jsonFile = "rentals.json";


    ifstream file("data.json");
    if (!file.is_open()) {
        cerr << "Failed to open JSON file." << endl;
        return;
    }

    // Read JSON content from file
    json jsonData;
    file >> jsonData;
    file.close();

    try {
        // Open SQLite database
        SQLite::Database db("your_database.db", SQLite::OPEN_READWRITE); // Replace "your_database.db" with your actual database filename

        // Prepare insert statement
        SQLite::Statement query(db, "INSERT INTO Rentals (id, car_id, customer_id, start_date, end_date) VALUES (?, ?, ?, ?, ?)");

        // Bind parameters and execute insert statements
        for (auto& rental : jsonData) {
            query.bind(1, rental["id"].get<int>());
            query.bind(2, rental["car_id"].get<int>());
            query.bind(3, rental["customer_id"].get<int>());
            query.bind(4, rental["start_date"].get<string>());
            query.bind(5, rental["end_date"].get<string>());
            query.exec();
            query.reset(); // Reset the query for the next iteration
        }
    } catch (exception& e) {
        cerr << "Exception caught: " << e.what() << endl;
        return;
    }

    cout << "Data imported successfully." << endl;

}

void importFromFile(){
    importCarFromFile();
}


void createRandomData(){

}


###
adsfsdf""""
