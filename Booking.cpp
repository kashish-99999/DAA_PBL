#include "Booking.h"
#include "Utilities.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <stack>

extern vector<Booking> bookings;
extern stack<Booking> cancelledBookings;

void bookTicket(string pname, string from, string to, string bDate, string bTime,
                string tDate, string tTime, int seats, string tClass) {
    if(!validateDate(bDate) || !validateTime(bTime) ||
       !validateDate(tDate) || !validateTime(tTime)) {
        cout<<"Invalid date/time format!\n"; return;
    }
    static int bookingCounter=bookings.size()+1;
    Booking b={bookingCounter++,pname,from,to,bDate,bTime,tDate,tTime,seats,tClass};
    bookings.push_back(b);
    saveBookings();
    cout<<"Booking successful!\nYour Booking ID is: "<<b.bookingId<<"\n";
}
