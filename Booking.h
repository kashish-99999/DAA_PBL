#ifndef BOOKING_H
#define BOOKING_H
#include <string>
using namespace std;

struct Booking {
    int bookingId;
    string passengerName;
    string fromStation;
    string toStation;
    string bookingDate;
    string bookingTime;
    string travelDate;
    string travelTime;
    int seatsBooked;
    string travelClass;
};

void bookTicket(string pname, string from, string to, string bDate, string bTime,
                string tDate, string tTime, int seats, string tClass);
void cancelTicket(int bookingId);
void saveBookings();
void loadBookings();

#endif
