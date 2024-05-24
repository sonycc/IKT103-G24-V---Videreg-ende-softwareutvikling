//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_IMPORTEXPORTSTUFF_H
#define PROSJEKT_IMPORTEXPORTSTUFF_H


#include <iostream>
#include <vector>
#include <fstream>

#include "../Objects/carStuff.h"
#include "../Objects/customerStuff.h"
#include "../Objects/bookingStuff.h"

#include "../../json.hpp"
#include "../SQLiteManager.h"


#include "../Services/customerService.h"
#include "../Services/bookingService.h"
#include "../Services/carService.h"


using json = nlohmann::json;

json queryToJson();

// Export the DB to a JSON file
void exportToFile();


//Import to the DB from a JSON file
void importFromFile();


#endif //PROSJEKT_IMPORTEXPORTSTUFF_H
