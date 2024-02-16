#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>

using namespace std;

map<int, vector<string>> readCSV(const string& filename) {
    map<int, vector<string>> data;
    ifstream file(filename);

    /*check that the file actually opened
     * this is fun when the debugger opens in a different way than the executable.
     * Maybe i should make add a way to check if it is in debug or not
    */
    if (!file.is_open()) {
        cerr << "Error opening the file: " << filename << endl;
        return data;
    }

    string line;
    // Skip the header line (After working with SQL i am tempted to make it so that you can reference the cells by what their header is called)
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        int identifier;

        // Assuming the first column is an identifiable integer
        if (getline(ss, cell, ',')) {
            try {
                identifier = stoi(cell);
            } catch (const std::invalid_argument& e) {
                //this was needed as i forgot the headers also exist
                cerr << "Error converting to integer in line: " << line << endl;
                continue;
            }
        } else {
            cerr << "Error parsing the identifier in line: " << line << endl;
            continue;
        }

        vector<string> row;
        while (getline(ss, cell, ',')) {
            row.push_back(cell);
        }

        data[identifier] = row;
    }

    return data;
}

int main() {
    const string Customers = R"(../customers.csv)";
    const string Orders = R"(../orders.csv)";
    const string Products = R"(../products.csv)";

    map<int, vector<string>> Customersdata = readCSV(Customers);
    map<int, vector<string>> Ordersdata = readCSV(Orders);
    map<int, vector<string>> Productsdata = readCSV(Products);

    // Display the data for Customers
    cout << "Customers data:" << endl;
    for (const auto& entry : Customersdata) {
        cout << "Identifier: " << entry.first << " ";
        for (const auto& cell : entry.second) {
            cout << cell << " ";
        }
        cout << endl;
    }

    // Display the data for Orders
    cout << "\nOrders data:" << endl;
    for (const auto& entry : Ordersdata) {
        cout << "Identifier: " << entry.first << " ";
        for (const auto& cell : entry.second) {
            cout << cell << " ";
        }
        cout << endl;
    }

    // Display the data for Products
    cout << "\nProducts data:" << endl;
    for (const auto& entry : Productsdata) {
        cout << "Identifier: " << entry.first << " ";
        for (const auto& cell : entry.second) {
            cout << cell << " ";
        }
        cout << endl;
    }

    return 0;
}
