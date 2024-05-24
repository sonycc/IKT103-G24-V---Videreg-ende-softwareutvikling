//
// Created by arne on 08/05/2024.
//


#include "importExportStuff.h"

using namespace std;


json queryToJson(){

    // Get the lists from the static functions in the services
    std::list<Customer> customers = CustomerService::listAllCustomersInDB();
    std::list<Booking> bookings = BookingService::listAllBookingInDB();
    std::list<Car> cars = CarService::listAllCarsInDB();

    // Convert lists to JSON
    json customersJson = json::array();
    for (const auto& customer : customers) {
        json row;
        row["CustomerNr"] = customer.getCustomerNr();
        row["Name"] = customer.getName();
        row["Age"] = customer.getAge();
        row["ClassA"] = customer.getClassA();
        row["ClassB"] = customer.getClassB();
        row["ClassC"] = customer.getClassC();
        row["ClassD"] = customer.getClassD();
        customersJson.push_back(row);
    }

    json bookingsJson = json::array();
    for (const auto& booking : bookings) {
        json row;
        row["RentalID"] = booking.getRentalID();
        row["Car"] = booking.getCar();
        row["Customer"] = booking.getCustomer();
        row["Start"] = booking.getStartDate();
        row["Stop"] = booking.getStopDate();
        bookingsJson.push_back(row);
    }

    json carsJson = json::array();
    for (const auto& car : cars) {
        json row;
        row["VIN"] = car.getVIN();
        row["CarBrand"] = car.getCarBrand();
        row["CarModel"] = car.getCarModel();
        row["CarType"] = car.getCarType();
        row["FuelType"] = car.getFuelType();
        row["KM"] = car.getKM();
        row["RegNr"] = car.getRegNr();
        carsJson.push_back(row);
    }

    //combine the jsons
    json completeJson;
    completeJson["cars"] = carsJson;
    completeJson["customers"] = customersJson;
    completeJson["rentals"] = bookingsJson;

    return completeJson;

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
        cerr << "JSON parsing error: " << e.what() << endl;
    } catch (const exception& e) {        cerr << "Exception caught during Customer import: " << e.what() << endl;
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

    json combinedData = queryToJson();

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


