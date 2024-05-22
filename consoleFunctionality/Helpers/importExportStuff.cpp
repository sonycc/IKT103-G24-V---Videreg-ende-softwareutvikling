//
// Created by arne on 08/05/2024.
//

#include <iostream>
#include <vector>
#include <fstream>

#include "sqlite3.h"

#include "importExportStuff.h"
#include "../Objects/carStuff.h"

#include "../../json.hpp"
#include "../SQLiteManager.h"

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


void importCarFromJSON(json jsonData) {

    jsonData = jsonData["cars"];

    try {
        // Prepare insert statement
        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Cars VALUES (?, ?, ?, ?, ?, ?, ?);");

        // Bind parameters and execute insert statements
        for (auto& car : jsonData) {

            query.bind(1, car["VIN"].get<string>());
            query.bind(2, car["CarBrand"].get<string>());
            query.bind(3, car["CarModel"].get<string>());
            query.bind(4, car["CarType"].get<string>());
            query.bind(5, car["FuelType"].get<string>());
            query.bind(6, stoi(car["KM"].get<string>()));
            query.bind(7, car["RegNr"].get<string>());

            query.exec();
            query.reset(); // Reset the query for the next iteration
            cout << "Data imported successfully for VIN: " << car["VIN"].get<string>() << endl;

        }
    } catch (exception& e) {
        cerr << "Exception caught during Car import: " << e.what() << endl;
        return;
    }

    cout << "Data imported successfully." << endl;

}
void importCostumersFromJSON(json jsonData) {


    jsonData = jsonData["customers"];

    try {
        // Bind parameters and execute insert statements
        for (auto& costumer : jsonData) {
            SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Customers VALUES (?, ?, ?, ?, ?, ?, ?)");
            query.bind(1, costumer["CustomerNr"].get<string>());
            query.bind(2, costumer["Name"].get<string>());
            query.bind(3, costumer["Age"].get<string>());
            query.bind(4, costumer["ClassA"].get<string>());
            query.bind(5, costumer["ClassB"].get<string>());
            query.bind(6, costumer["ClassC"].get<string>());
            query.bind(7, costumer["ClassD"].get<string>());

            query.exec();
            query.reset(); // Reset the query for the next iteration
        }
    } catch (const nlohmann::json::type_error& e) {
        // Handle the JSON parsing error
        std::cerr << "JSON parsing error: " << e.what() << std::endl;
    } catch (const std::exception& e) {        cerr << "Exception caught during Customer import: " << e.what() << endl;
        return;
    }


    cout << "Data imported successfully." << endl;

}
void importRentalsFromJSON(json jsonData) {

    jsonData = jsonData["rentals"];

    try {
        // Prepare insert statement
        SQLite::Statement query(SQLiteManager::getInstance().getDatabase(), "INSERT INTO Rentals VALUES (?, ?, ?, ?, ?)");

        // Bind parameters and execute insert statements
        for (auto& rental : jsonData) {
            query.bind(1, rental["RentalID"].get<string>());
            query.bind(2, rental["Car"].get<string>());
            query.bind(3, rental["Customer"].get<string>());
            query.bind(4, rental["Start"].get<string>());
            query.bind(5, rental["Stop"].get<string>());
            query.exec();
            query.reset(); // Reset the query for the next iteration
        }
    } catch (exception& e) {
        cerr << "Exception caught during Rental import: " << e.what() << endl;
        return;
    }

    cout << "Data imported successfully." << endl;

}

void exportToFile() {
    json cars = queryToJson(SQLiteManager::getInstance().getDatabase().getFilename(), "SELECT * FROM Cars");
    json customers = queryToJson(SQLiteManager::getInstance().getDatabase().getFilename(), "SELECT * FROM Customers");
    json rentals = queryToJson(SQLiteManager::getInstance().getDatabase().getFilename(), "SELECT * FROM Rentals");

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
void importFromFile(){

    cout << "Please name the file to import from (no file extension): " << endl;

    string filename;
    getline(cin, filename);
    filename = filename + ".json";

    json jsonData = readFromJsonFile(filename);

    importCarFromJSON(jsonData);
    importCostumersFromJSON(jsonData);
    importRentalsFromJSON(jsonData);
}

//Placeholder if we wanted
void createRandomData(){

}

//Placeholder if we wanted
void deleteAllTableData(){
    //save to a backup file
    //delete but don't drop tables
}


