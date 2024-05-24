//
// Created by sondr on 18/05/2024.
//

#ifndef PROSJEKT_CUSTOMERSERVICE_H
#define PROSJEKT_CUSTOMERSERVICE_H


#include <list>
#include "../Objects/customerStuff.h"

class CustomerService {
private:

public:
    //The wizards and basic DB handler
    static Customer addCustomerWizard();
    static void addCustomerToDB(Customer customer);

    static Customer editCustomerWizard();
    static void editCustomerInDB(Customer customer);

    static Customer removeCustomerWizard();
    static void removeCustomerFromDB(Customer customer);


    //Get all customer from DB
    static list<Customer> listAllCustomersInDB();

};


#endif //PROSJEKT_CUSTOMERSERVICE_H
