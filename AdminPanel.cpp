#include "AdminPanel.h"
#include "Train.h"
#include "Booking.h"
#include <iostream>
#include <vector>
using namespace std;

extern vector<Booking> bookings;

void adminMenu() {
    int choice;
    do {
        cout<<"\nAdmin Menu:\n1. Add Train\n2. View All Bookings\n3. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){
            string id,name; int seats;
            cout<<"Enter Train ID: "; cin>>id;
            cout<<"Enter Train Name: "; cin>>name;
            cout<<"Enter Seats: "; cin>>seats;
            addTrain(id,name,seats);
        } else if(choice==2){
            if(bookings.empty()) cout<<"No bookings available!\n";
            else {
                for(auto &b:bookings)
                    cout<<"BookingID:"<<b.bookingId<<" Passenger:"<<b.passengerName
                        <<" From:"<<b.fromStation<<" To:"<<b.toStation
                        <<" Travel:"<<b.travelDate<<" "<<b.travelTime
                        <<" Seats:"<<b.seatsBooked<<" Class:"<<b.travelClass<<"\n";
            }
        }
    } while(choice!=3);
}
