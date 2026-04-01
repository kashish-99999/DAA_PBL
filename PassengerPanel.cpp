#include "PassengerPanel.h"
#include "Booking.h"
#include <iostream>
#include <vector>
using namespace std;

extern vector<Booking> bookings;

void passengerMenu(string uname) {
    int choice;
    do {
        cout<<"\nPassenger Menu:\n1. Book Ticket\n2. Cancel Ticket\n3. View Bookings\n4. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){
            string from,to,bDate,bTime,tDate,tTime,tClass;
            int seats;
            cout<<"Enter From Station: "; cin>>from;
            cout<<"Enter To Station: "; cin>>to;
            cout<<"Enter Booking Date (DD/MM/YYYY): "; cin>>bDate;
            cout<<"Enter Booking Time (HH:MM): "; cin>>bTime;
            cout<<"Enter Travel Date (DD/MM/YYYY): "; cin>>tDate;
            cout<<"Enter Travel Time (HH:MM): "; cin>>tTime;
            cout<<"Enter No. of Seats: "; cin>>seats;
            cout<<"Enter Class (AC1/AC2/3T/Sleeper/General/CC): "; cin>>tClass;
            bookTicket(uname,from,to,bDate,bTime,tDate,tTime,seats,tClass);
        } else if(choice==2){
            int bid; cout<<"Enter Booking ID: "; cin>>bid;
            cancelTicket(bid);
        } else if(choice==3){
            bool found=false;
            for(auto &b:bookings) if(b.passengerName==uname){
                cout<<"BookingID:"<<b.bookingId<<" From:"<<b.fromStation<<" To:"<<b.toStation
                    <<" Travel:"<<b.travelDate<<" "<<b.travelTime
                    <<" Seats:"<<b.seatsBooked<<" Class:"<<b.travelClass<<"\n";
                found=true;
            }
            if(!found) cout<<"No bookings found for you!\n";
        }
    } while(choice!=4);
}
