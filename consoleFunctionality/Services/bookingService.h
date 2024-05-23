//
// Created by sondr on 18/05/2024.
//

#ifndef PROSJEKT_BOOKINGSERVICE_H
#define PROSJEKT_BOOKINGSERVICE_H

#include <list>
#include "../Objects/bookingStuff.h"
#include "../Objects/carStuff.h"
#include "../Objects/customerStuff.h"


class bookingService {
private:

public:
    static Booking assignCarToCustomer();
    static Booking unassignCarFromCustomer();

};


#endif //PROSJEKT_BOOKINGSERVICE_H
