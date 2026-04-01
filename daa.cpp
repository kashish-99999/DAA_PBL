#include <bits/stdc++.h>
using namespace std;

// ---------------- Structures ----------------
struct User {
    string username, password, role;
};

struct Train {
    string id;            // Train number or code
    string name;          // Train name
    string fromStation;   // Origin station
    string toStation;     // Destination station
    int seats;            // Available seats
    string departureTime; // Departure time
};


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
    string PNR;
};

// ---------------- Globals ----------------
vector<User> users;
vector<Train> trains;
vector<Booking> bookings;
stack<Booking> cancelledBookings;

// ---------------- Utilities ----------------
bool isStrongPassword(string pass) {
    bool hasUpper=false, hasLower=false, hasDigit=false, hasSpecial=false;
    for(char c:pass){
        if(isupper(c)) hasUpper=true;
        else if(islower(c)) hasLower=true;
        else if(isdigit(c)) hasDigit=true;
        else hasSpecial=true;
    }
    return pass.size()>=8 && hasUpper && hasLower && hasDigit && hasSpecial;
}

bool validateDate(string date) {
    if(!(date.size()==10 && date[2]=='/' && date[5]=='/')) return false;
    int d=stoi(date.substr(0,2));
    int m=stoi(date.substr(3,2));
    int y=stoi(date.substr(6,4));
    if(y<2024 || m<1 || m>12 || d<1 || d>31) return false;
    return true;
}

bool validateTime(string time) {
    if(time.size()!=5 || time[2]!=':') return false;
    int h=stoi(time.substr(0,2));
    int m=stoi(time.substr(3,2));
    if(h<0 || h>23 || m<0 || m>59) return false;
    return true;
}

string getValidDate(string prompt) {
    string date;
    while(true) {
        cout<<prompt; cin>>date;
        if(validateDate(date)) return date;
        cout<<"Invalid date! Please re-enter.\n";
    }
}

string getValidTime(string prompt) {
    string time;
    while(true) {
        cout<<prompt; cin>>time;
        if(validateTime(time)) return time;
        cout<<"Invalid time! Please re-enter.\n";
    }
}

string generatePNR() {
    static int counter = 1000;
    return "PNR" + to_string(counter++);
}

// ---------------- File I/O ----------------
void saveUsers(string filename, string role) {
    ofstream fout(filename);
    for(auto &u:users) if(u.role==role)
        fout<<u.username<<" "<<u.password<<" "<<u.role<<"\n";
    fout.close();
}

void loadUsers(string filename, string role) {
    ifstream fin(filename);
    string uname,pass,r;
    while(fin>>uname>>pass>>r) if(r==role) users.push_back({uname,pass,r});
    fin.close();
}

void saveBookings() {
    ofstream fout("bookings.txt");
    for(auto &b:bookings)
        fout<<b.bookingId<<" "<<b.passengerName<<" "<<b.fromStation<<" "<<b.toStation<<" "
            <<b.bookingDate<<" "<<b.bookingTime<<" "<<b.travelDate<<" "<<b.travelTime<<" "
            <<b.seatsBooked<<" "<<b.travelClass<<" "<<b.PNR<<"\n";
    fout.close();
}

void loadBookings() {
    ifstream fin("bookings.txt");
    Booking b;
    while(fin>>b.bookingId>>b.passengerName>>b.fromStation>>b.toStation
             >>b.bookingDate>>b.bookingTime>>b.travelDate>>b.travelTime
             >>b.seatsBooked>>b.travelClass>>b.PNR)
        bookings.push_back(b);
    fin.close();
}

// ---------------- Authentication ----------------
bool signup(string uname, string role) {
    string pass;
    while(true){
        cout<<"Enter Password: "; cin>>pass;
        if(isStrongPassword(pass)) break;
        else cout<<"Weak password! Must be 8+ chars with upper, lower, digit, special.\n";
    }
    for(auto &u:users) if(u.username==uname) {
        cout<<"Username already exists!\n"; return false;
    }
    users.push_back({uname,pass,role});
    cout<<"Signup successful!\n";
    if(role=="passenger") saveUsers("passengers.txt","passenger");
    else if(role=="incharge") saveUsers("incharge.txt","incharge");
    return true;
}

bool login(string uname, string pass, string role) {
    for(auto &u:users) {
        if(u.username==uname && u.password==pass && u.role==role) {
            cout<<"Login successful as "<<role<<"!\n";
            return true;
        }
    }
    cout<<"Invalid credentials!\n";
    return false;
}

// ---------------- Booking ----------------
Train* findTrain(string from, string to) {
    for(auto &t:trains) {
        if(t.fromStation==from && t.toStation==to) return &t;
    }
    return nullptr;
}

void saveTrains() {
    ofstream fout("trains.txt");
    for(auto &t:trains)
        fout<<t.id<<" "<<t.name<<" "<<t.fromStation<<" "<<t.toStation<<" "
            <<t.seats<<" "<<t.departureTime<<"\n";
    fout.close();
}

void loadTrains() {
    ifstream fin("trains.txt");
    Train t;
    while(fin>>t.id>>t.name>>t.fromStation>>t.toStation>>t.seats>>t.departureTime)
        trains.push_back(t);
    fin.close();
}

void addTrain(string id, string name, string from, string to, int seats, string depTime) {
    trains.push_back({id,name,from,to,seats,depTime});
    saveTrains(); // persist to file
    cout<<"Train added: "<<name<<" ("<<id<<") Route: "<<from<<" -> "<<to
        <<" Seats:"<<seats<<" Departure:"<<depTime<<"\n";
}



void bookTicket(string pname, string from, string to) {
    Train* train = findTrain(from,to);
    if(!train) {
        cout<<"No train available for "<<from<<" to "<<to<<"!\n";
        cout<<"Available trains:\n";
        for(auto &t:trains)
            cout<<"TrainID:"<<t.id<<" Name:"<<t.name
                <<" Route:"<<t.fromStation<<" -> "<<t.toStation
                <<" Seats:"<<t.seats<<" Departure:"<<t.departureTime<<"\n";
        return; // stop booking here
    }

    // If a train is found, show its details and continue with date/time input
    cout<<"Train Found: "<<train->name<<" ("<<train->id<<") Route: "
        <<train->fromStation<<" -> "<<train->toStation
        <<" Departure: "<<train->departureTime<<" Seats Left: "<<train->seats<<"\n";

    string bDate = getValidDate("Enter Booking Date (DD/MM/YYYY): ");
    string bTime = getValidTime("Enter Booking Time (HH:MM): ");
    string tDate = getValidDate("Enter Travel Date (DD/MM/YYYY): ");
    string tTime = getValidTime("Enter Travel Time (HH:MM): ");
    int seats; cout<<"Enter No. of Seats: "; cin>>seats;
    string tClass; cout<<"Enter Class (AC1/AC2/3T/Sleeper/General/CC): "; cin>>tClass;

    if(train->seats < seats) {
        cout<<"Not enough seats! Only "<<train->seats<<" left.\n";
        return;
    }

    train->seats -= seats;
    static int bookingCounter=bookings.size()+1;
    string pnr = generatePNR();
    Booking b={bookingCounter++,pname,from,to,bDate,bTime,tDate,tTime,seats,tClass,pnr};
    bookings.push_back(b);
    saveBookings();
    saveTrains(); // <-- make sure updated seat counts persist
    cout<<"Booking confirmed!\nPNR: "<<pnr<<" Seats booked: "<<seats<<" Train: "<<train->name<<"\n";
}

void cancelTicket(int bookingId) {
    for(auto it=bookings.begin(); it!=bookings.end(); ++it) {
        if(it->bookingId==bookingId) {
            cancelledBookings.push(*it);
            for(auto &t:trains) {
                if(t.id == it->fromStation + "-" + it->toStation) {
                    t.seats += it->seatsBooked;
                    break;
                }
            }
            cout<<"Cancelled booking ID: "<<bookingId<<" (PNR: "<<it->PNR<<")\n";
            bookings.erase(it);
            saveBookings();
            return;
        }
    }
    cout<<"Booking not found!\n";
}

void adminCancelTicket() {
    string key;
    cout<<"Enter PNR or Username to cancel: ";
    cin>>key;
    for(auto it=bookings.begin(); it!=bookings.end(); ++it) {
        if(it->passengerName==key || it->PNR==key) {
            cout<<"Cancelling booking for "<<it->passengerName<<" (PNR: "<<it->PNR<<")\n";
            bookings.erase(it);
            saveBookings();
            return;
        }
    }
    cout<<"No booking found!\n";
}

void adminMenu() {
    int choice;
    do {
        cout<<"\nAdmin Menu:\n1. Add Train\n2. View All Bookings\n3. View Trains\n4. Cancel Ticket\n5. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){
            string from,to,id,name,dep; int seats;
           cout<<"Enter Train ID (e.g., 101): "; cin>>id;
cout<<"Enter Train Name: "; cin>>name;
cout<<"Enter From Station: "; cin>>from;
cout<<"Enter To Station: "; cin>>to;
cout<<"Enter Seats: "; cin>>seats;
cout<<"Enter Departure Time (HH:MM): "; cin>>dep;
addTrain(id,name,from,to,seats,dep);

        } else if(choice==2){
            if(bookings.empty()) cout<<"No bookings available!\n";
            else {
                                for(auto &b:bookings)
                    cout<<"BookingID:"<<b.bookingId<<" Passenger:"<<b.passengerName
                        <<" From:"<<b.fromStation<<" To:"<<b.toStation
                        <<" Travel:"<<b.travelDate<<" "<<b.travelTime
                        <<" Seats:"<<b.seatsBooked<<" Class:"<<b.travelClass
                        <<" PNR:"<<b.PNR<<"\n";
            }
        } else if(choice==3){
            if(trains.empty()) cout<<"No trains available!\n";
            else {
                for(auto &t:trains)
                    cout<<"TrainID:"<<t.id<<" Name:"<<t.name<<" Seats Left:"<<t.seats
                        <<" Departure:"<<t.departureTime<<"\n";
            }
        } else if(choice==4){
            adminCancelTicket();
        }
    } while(choice!=5);
}

// ---------------- Passenger ----------------
void passengerMenu(string uname) {
    int choice;
    do {
        cout<<"\nPassenger Menu:\n1. Book Ticket\n2. Cancel Ticket\n3. View Bookings\n4. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){
            string from,to;
            cout<<"Enter From Station: "; cin>>from;
            cout<<"Enter To Station: "; cin>>to;
            bookTicket(uname,from,to);
        } else if(choice==2){
            int bid; cout<<"Enter Booking ID: "; cin>>bid;
            cancelTicket(bid);
        } else if(choice==3){
            bool found=false;
            for(auto &b:bookings) if(b.passengerName==uname){
                cout<<"BookingID:"<<b.bookingId<<" From:"<<b.fromStation<<" To:"<<b.toStation
                    <<" Travel:"<<b.travelDate<<" "<<b.travelTime
                    <<" Seats:"<<b.seatsBooked<<" Class:"<<b.travelClass
                    <<" PNR:"<<b.PNR<<"\n";
                found=true;
            }
            if(!found) cout<<"No bookings found for you!\n";
        }
    } while(choice!=4);
}

// ---------------- Incharge ----------------
void inchargeMenu(string uname) {
    cout<<"\nTrain Incharge Panel\n";
    cout<<"Logged in as: "<<uname<<"\n";
    cout<<"(Future expansion: manage train schedules, delays, etc.)\n";
}

int main() {
    cout<<"Welcome to RailEase - Smart Train Ticket Reservation System\n";


    loadUsers("passengers.txt","passenger");
loadUsers("incharge.txt","incharge");
loadBookings();
loadTrains();   


    int choice;
    do {
        cout<<"\nSelect Role:\n1. Admin\n2. Passenger\n3. Train Incharge\n4. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){ 
            string pass;
            cout<<"Enter Admin Password: "; cin>>pass;
            while(pass!="3FA"){
                cout<<"Incorrect password! Try again: ";
                cin>>pass;
            }
            cout<<"Admin login successful!\n";
            adminMenu();
        } else if(choice==2){
            int sub;
            cout<<"\nPassenger Panel:\n1. Signup\n2. Login\nChoice: ";
            cin>>sub;
            if(sub==1){
                string uname; cout<<"Enter Username: "; cin>>uname;
                signup(uname,"passenger");
            } else if(sub==2){
                string uname,pass; cout<<"Enter Username: "; cin>>uname;
                cout<<"Enter Password: "; cin>>pass;
                if(login(uname,pass,"passenger")) passengerMenu(uname);
            }
        } else if(choice==3){ 
            int sub;
            cout<<"\nTrain Incharge Panel:\n1. Signup\n2. Login\nChoice: ";
            cin>>sub;
            if(sub==1){
                string uname; cout<<"Enter Username: "; cin>>uname;
                signup(uname,"incharge");
            } else if(sub==2){
                string uname, pass;
                cout<<"Enter Username: "; cin>>uname;
                cout<<"Enter Password: "; cin>>pass;
                if(login(uname,pass,"incharge")) inchargeMenu(uname);
            }
        }
    } while(choice!=4);

    cout<<"Thank you for using RailEase!\n";
    return 0;
}
