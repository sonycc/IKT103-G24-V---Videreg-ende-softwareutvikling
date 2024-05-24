//
// Created by sondr on 18/05/2024.
//

#ifndef PROSJEKT_BOOKINGSERVICE_H
#define PROSJEKT_BOOKINGSERVICE_H

#include <list>
#include "../Objects/bookingStuff.h"
#include "../Objects/carStuff.h"
#include "../Objects/customerStuff.h"


class BookingService {
private:

public:
    static Booking assignCarToBooking();
    static Booking assignCustomerToBooking(Booking booking);

    static Booking unassignCarFromCustomer();

    static void sendBookingToSystem(Booking booking);

    static list<Booking> listAllBookingInDB();
};


#endif //PROSJEKT_BOOKINGSERVICE_H
