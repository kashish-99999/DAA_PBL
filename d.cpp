#include <bits/stdc++.h>
using namespace std;

// ---------------- Structures ----------------
struct User {
    string username, password, role;
};

struct Train {
    string id;            // Train number/code
    string name;          // Train name
    string fromStation;   // Origin
    string toStation;     // Destination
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
map<string, vector<pair<string,int>>> graph; // station graph for BFS/DFS/Dijkstra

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


void saveTrains() {
    ofstream fout("trains.txt");
    for(auto &t:trains)
        fout<<t.id<<" "<<t.name<<" "<<t.fromStation<<" "<<t.toStation<<" "
            <<t.seats<<" "<<t.departureTime<<"\n";
    fout.close();
}
void loadTrains() 
{
    ifstream fin("trains.txt");
    Train t;
    while(fin >> t.id >> t.name >> t.fromStation >> t.toStation >> t.seats >> t.departureTime) {
       
        if(t.id != "0" && t.name != "0" && t.seats > 0) {
            trains.push_back(t);
        }
    }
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

int binarySearchTrain(vector<Train> &trains, string id) {
    int l=0, r=trains.size()-1;
    while(l<=r) {
        int mid=(l+r)/2;
        if(trains[mid].id==id) return mid;
        else if(trains[mid].id<id) l=mid+1;
        else r=mid-1;
    }
    return -1;
}

bool compareByTime(const Train &a, const Train &b) {
    return a.departureTime < b.departureTime;
}
void sortTrainsByTime(vector<Train> &trains) {
    sort(trains.begin(), trains.end(), compareByTime);
}

void addRoute(string from, string to, int distance) {
    graph[from].push_back({to,distance});
    graph[to].push_back({from,distance});
}

bool isReachable(string from, string to) {
    queue<string> q; map<string,bool> visited;
    q.push(from); visited[from]=true;
    while(!q.empty()) {
        string u=q.front(); q.pop();
        if(u==to) return true;
        for(auto &edge:graph[u]) {
            if(!visited[edge.first]) {
                visited[edge.first]=true;
                q.push(edge.first);
            }
        }
    }
    return false;
}

void dijkstra(string source, string target) {
   
    map<string,int> dist;
    map<string,string> parent;

    
    for(auto &p:graph) dist[p.first] = INT_MAX;
    dist[source] = 0;

    
    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> pq;
    pq.push(make_pair(0, source));

    while(!pq.empty()) {
        auto top = pq.top(); pq.pop();
        int d = top.first;
        string u = top.second;

        if(d > dist[u]) continue;

        for(auto &edge : graph[u]) {
            string v = edge.first;
            int w = edge.second;
            if(dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

   
    if(dist[target] == INT_MAX) {
        cout<<"No path found from "<<source<<" to "<<target<<"\n";
        return;
    }

   
    cout<<"Best route from "<<source<<" to "<<target<<" (distance "<<dist[target]<<"):\n";
    vector<string> path;
    for(string v = target; v != source; v = parent[v]) {
        path.push_back(v);
    }
    path.push_back(source);
    reverse(path.begin(), path.end());

    for(auto &s : path) cout<<s<<" ";
    cout<<"\n";
}

Train* findTrain(string from, string to) {
    for(auto &t:trains) {
        if(t.fromStation==from && t.toStation==to) return &t;
    }
    return nullptr;
}

void bookTicket(string pname, string from, string to) {
    Train* train = findTrain(from,to);
    if(!train) {
        if(!isReachable(from,to)) {
            cout<<"No route available from "<<from<<" to "<<to<<"!\n";
            return;
        }
        cout<<"No direct train found. Suggesting best route:\n";
        dijkstra(from,to);
        return;
    }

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
    saveTrains();
    cout<<"Booking confirmed!\nPNR: "<<pnr<<" Seats booked: "<<seats<<" Train: "<<train->name<<"\n";
}

// ---------------- Admin Menu ----------------
// ---------------- Admin Menu ----------------
void adminMenu() {
    int choice;
    do {
        cout<<"\nAdmin Menu:\n"
            <<"1. Add Train\n"
            <<"2. View All Bookings\n"
            <<"3. View Trains (Sorted by Time)\n"
            <<"4. Search Train by ID\n"
            <<"5. Cancel Ticket\n"
            <<"6. Exit\nChoice: ";
        cin>>choice;

        if(choice==1){
            string id,name,from,to,dep; int seats,dist;
            cout<<"Enter Train ID: "; cin>>id;
            cout<<"Enter Train Name: "; cin>>name;
            cout<<"Enter From Station: "; cin>>from;
            cout<<"Enter To Station: "; cin>>to;
            cout<<"Enter Seats: "; cin>>seats;
            cout<<"Enter Departure Time (HH:MM): "; cin>>dep;
            cout<<"Enter Distance (for graph): "; cin>>dist;

            trains.push_back({id,name,from,to,seats,dep});
            addRoute(from,to,dist); // add to graph
            saveTrains();
            cout<<"Train added successfully!\n";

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
                sortTrainsByTime(trains); // sorting embedded
                for(auto &t:trains)
                    cout<<"TrainID:"<<t.id<<" Name:"<<t.name
                        <<" Route:"<<t.fromStation<<" -> "<<t.toStation
                        <<" Seats:"<<t.seats<<" Departure:"<<t.departureTime<<"\n";
            }

        } else if(choice==4){
            string id; cout<<"Enter Train ID to search: "; cin>>id;
            int idx = binarySearchTrain(trains,id);
            if(idx!=-1)
                cout<<"Found Train: "<<trains[idx].name<<" Route: "
                    <<trains[idx].fromStation<<" -> "<<trains[idx].toStation
                    <<" Seats:"<<trains[idx].seats<<" Departure:"<<trains[idx].departureTime<<"\n";
            else cout<<"Train not found!\n";

        } else if(choice==5){
            string key; cout<<"Enter PNR or Username to cancel: "; cin>>key;
            bool found=false;
            for(auto it=bookings.begin(); it!=bookings.end(); ++it) {
                if(it->passengerName==key || it->PNR==key) {
                    cout<<"Cancelling booking for "<<it->passengerName<<" (PNR: "<<it->PNR<<")\n";
                    bookings.erase(it);
                    saveBookings();
                    found=true;
                    break;
                }
            }
            if(!found) cout<<"No booking found!\n";
        }

    } while(choice!=6);
}

// ---------------- Passenger Menu ----------------
void passengerMenu(string uname) {
    int choice;
    do {
        cout<<"\nPassenger Menu:\n"
            <<"1. Book Ticket\n"
            <<"2. Cancel Ticket\n"
            <<"3. View My Bookings\n"
            <<"4. Exit\nChoice: ";
        cin>>choice;

        if(choice==1){
            string from,to;
            cout<<"Enter From Station: "; cin>>from;
            cout<<"Enter To Station: "; cin>>to;
            bookTicket(uname,from,to);

        } else if(choice==2){
            int bid; cout<<"Enter Booking ID: "; cin>>bid;
            bool found=false;
            for(auto it=bookings.begin(); it!=bookings.end(); ++it) {
                if(it->bookingId==bid && it->passengerName==uname) {
                    cout<<"Cancelled booking ID: "<<bid<<" (PNR: "<<it->PNR<<")\n";
                    it=bookings.erase(it);
                    saveBookings();
                    saveTrains();
                    found=true;
                    break;
                }
            }
            if(!found) cout<<"No booking found with that ID!\n";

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

// ---------------- Main ----------------
int main() {
    cout<<"Welcome to RailEase - Smart Train Ticket Reservation System\n";

    // Load saved data
    loadTrains();
    loadBookings();

    int choice;
    do {
        cout<<"\nSelect Role:\n1. Admin\n2. Passenger\n3. Exit\nChoice: ";
        cin>>choice;
        if(choice==1){ // Admin
            string pass;
            cout<<"Enter Admin Password: "; cin>>pass;
            while(pass!="3FA"){
                cout<<"Incorrect password! Try again: ";
                cin>>pass;
            }
            cout<<"Admin login successful!\n";
            adminMenu();

        } else if(choice==2){ // Passenger
            string uname;
            cout<<"Enter Username: "; cin>>uname;
            passengerMenu(uname);
        }
    } while(choice!=3);

    cout<<"Thank you for using RailEase!\n";
    return 0;
}
