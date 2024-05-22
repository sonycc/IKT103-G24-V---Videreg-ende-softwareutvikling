//
// Created by sondr on 18/05/2024.
//

#ifndef PROSJEKT_CARSERVICE_H
#define PROSJEKT_CARSERVICE_H


#include <list>
#include "../Objects/carStuff.h"

class CarService {
private:

public:
    //The wizards and basic DB handler
    static Car addCarWizard();
    static void addCarToDB(Car car);

    static Car editCarWizard();
    static void editCarInDB(Car car);

    static Car removeCarWizard();
    static void removeCarFromDB(Car car);


    //Get all cars from DB
    static list<Car> listAllCarsInDB();

    //Get all available cars from DB
    static list<Car> listAllAvailableCarsInDB();

};


#endif //PROSJEKT_CARSERVICE_H
