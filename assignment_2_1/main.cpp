#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>
#include <algorithm>

using namespace std;

map<int, vector<string>> readCSV(const string& filename) {
    map<int, vector<string>> data;
    ifstream file(filename);

    /*check that the file actually opened
     * this is fun when the debugger opens in a different way than the executable.
     * Maybe I should make add a way to check if it is in debug or not
    */
    if (!file.is_open()) {
        cerr << "Error opening the file: " << filename << endl;
        return data;
    }

    string line;
    // Skip the header line (After working with SQL I am tempted to make it so that you can reference the cells by what their header is called)
    getline(file, line);

    while (getline(file, line)) {
        //remove "
        line.erase(remove(line.begin(), line.end(), '\"'), line.end());
        stringstream ss(line);
        string cell;
        int identifier;

        // Assuming the first column is an identifiable integer
        if (getline(ss, cell, ',')) {
            try {
                identifier = stoi(cell);
            } catch (const std::invalid_argument& e) {
                //this was needed as I forgot the headers also exist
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
    const string Customers = R"(customers.csv)";
    const string Orders = R"(orders.csv)";
    const string Products = R"(products.csv)";

    map<int, vector<string>> Customersdata = readCSV(Customers);
    map<int, vector<string>> Ordersdata = readCSV(Orders);
    map<int, vector<string>> Productsdata = readCSV(Products);

    // Display the data for Customers
    cout << "Customers data:" << endl;
    for (const auto& entry : Customersdata) {
        cout  << "Customer: " << entry.second[0] << ", " << entry.second[1] << endl;
    }


    // Display the data for Products
    cout << "\nProducts data:" << endl;
    for (const auto& entry : Productsdata) {
        cout  << "Product: " << entry.second[0] << ", " << entry.second[1] << endl;
    }


    cout << "\nTotal Amount ordered per product:" << endl;
    for (const auto& products : Productsdata) {
        int i = 0;
        for (const auto& entry : Ordersdata) {
            if (entry.second[1] == to_string(products.first)){
                i += stoi(entry.second[2]);
            }
        }
        cout << products.second[0] << " amount: " << i << endl;
    }



    cout << "\nTotal money spent per product:" << endl;
    for (const auto& products : Productsdata) {
        int i = 0;
        for (const auto& entry : Ordersdata) {
            if (entry.second[1] == to_string(products.first)){
                i += stoi(products.second[1])*stoi(entry.second[2]);
            }
        }
        cout << products.second[0] << " gross income: " << i << endl;
    }


    cout << "\nTotal money spent per customer:" << endl;
    //iterate over costumerss
    for (const auto& customers : Customersdata) {
        int i = 0;
        //iterate over order data
        for (const auto& entry : Ordersdata) {
            //if the order belongs to the costumer
            if (entry.second[0] == to_string(customers.first)){
                //add the product(ammount) * product(price)
                i += stoi(Productsdata[stoi(entry.second[1])][1]) * stoi(entry.second[2]);
            }
        }
        cout  << customers.second[0] << " money spent: " << i << endl;
    }

    return 0;
}
