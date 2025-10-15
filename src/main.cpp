#include <iostream>
#include <vector>
#include <limits>
#include <memory>
#include <iomanip>
#include <algorithm>

#include "ansi.h"
#include "user.h"
#include "file_db.h"
#include "payment.h"
#include "booking.h"
#include "admin.h"
#include "types.h"

using namespace std;

static void pressEnter(){
  cout << ansi::dim("[Press Enter to continue]") << flush;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
static int readInt(const string& prompt, int minv, int maxv){
  while(true){
    cout << prompt;
    int v; 
    if(cin >> v && v>=minv && v<=maxv){ cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; }
    cout << ansi::err("Invalid input.\n");
    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}
static string readLine(const string& prompt){
  cout << prompt;
  string s; getline(cin, s); return s;
}

static void showRoutes(){
  vector<Route> routes; FileDB::loadRoutes(routes);
  AdminService::listRoutes(routes);
}
static void showHotels(){
  vector<Hotel> hotels; FileDB::loadHotels(hotels);
  AdminService::listHotels(hotels);
}
static void showUserBookings(const string& username){
  vector<BookingRow> rows; FileDB::loadBookings(rows);
  cout << ansi::title("Your Bookings") << "\n";
  for(const auto& b : rows){
    if(b.username == username){
      cout << " - #" << b.id << " [" << b.kind << "] ref:" << b.refId
           << " qty:" << b.quantity << " amount:" << fixed << setprecision(2) << b.amount
           << " status:" << (b.active?"Active":"Cancelled") << " at " << b.createdAt
           << " via " << b.payMethod << "(" << b.payTxnId << ")\n";
    }
  }
}

static bool bookTransportFlow(const string& username){
  showRoutes();
  string rid = readLine("Enter Route ID to book: ");
  int seats = readInt("Enter seats (1-6): ", 1, 6);

  auto method = readInt("Payment Method: 1) UPI  2) Card: ", 1, 2);
  unique_ptr<Payment> pay;
  if(method==1){
    string upi = readLine("Enter UPI ID: ");
    pay = make_unique<UPIPayment>(upi);
  } else {
    string card = readLine("Enter Card Number: ");
    pay = make_unique<CardPayment>(card);
  }

  string bid = FileDB::nextId("B");
  TransportBooking tb(bid, username, rid, seats);
  try{
    if(tb.book(std::move(pay))){
      cout << ansi::ok("Booking successful! ") << tb.summary() << "\n";
      return true;
    }
  } catch(const exception& e){
    cout << ansi::err(string("Error: ") + e.what() + "\n");
  }
  cout << ansi::err("Booking failed.\n");
  return false;
}

static bool bookHotelFlow(const string& username){
  showHotels();
  string hid = readLine("Enter Hotel ID to book: ");
  int nights = readInt("Enter nights (1-30): ", 1, 30);

  auto method = readInt("Payment Method: 1) UPI  2) Card: ", 1, 2);
  unique_ptr<Payment> pay;
  if(method==1){
    string upi = readLine("Enter UPI ID: ");
    pay = make_unique<UPIPayment>(upi);
  } else {
    string card = readLine("Enter Card Number: ");
    pay = make_unique<CardPayment>(card);
  }

  string bid = FileDB::nextId("B");
  HotelBooking hb(bid, username, hid, nights);
  try{
    if(hb.book(std::move(pay))){
      cout << ansi::ok("Booking successful! ") << hb.summary() << "\n";
      return true;
    }
  } catch(const exception& e){
    cout << ansi::err(string("Error: ") + e.what() + "\n");
  }
  cout << ansi::err("Booking failed.\n");
  return false;
}

static void cancelBookingFlow(const string& username){
  vector<BookingRow> rows; FileDB::loadBookings(rows);
  vector<BookingRow> mine;
  for(const auto& r : rows) if(r.username==username && r.active) mine.push_back(r);
  if(mine.empty()){ cout << ansi::warn("No active bookings.\n"); return; }

  cout << ansi::title("Active Bookings") << "\n";
  for(const auto& b : mine){
    cout << " - #" << b.id << " [" << b.kind << "] ref:" << b.refId
         << " qty:" << b.quantity << " amount:" << fixed << setprecision(2) << b.amount << "\n";
  }
  string bid = readLine("Enter Booking ID to cancel: ");

  auto it = find_if(rows.begin(), rows.end(), [&](const BookingRow& r){return r.id==bid && r.username==username && r.active;});
  if(it == rows.end()){ cout << ansi::err("No such active booking.\n"); return; }

  bool ok=false;
  if(it->kind=="Transport"){
    TransportBooking tb(it->id, it->username, it->refId, it->quantity);
    ok = tb.cancel();
  }else{
    HotelBooking hb(it->id, it->username, it->refId, it->quantity);
    ok = hb.cancel();
  }
  cout << (ok? ansi::ok("Cancelled.\n"): ansi::err("Cancel failed.\n"));
}

static void userMenu(const User& user){
  while(true){
    cout << "\n" << ansi::title("User Menu") << " (" << user.username << ")\n";
    cout << " 1) Browse Routes\n";
    cout << " 2) Book Transport\n";
    cout << " 3) Browse Hotels\n";
    cout << " 4) Book Hotel\n";
    cout << " 5) View My Bookings\n";
    cout << " 6) Cancel a Booking\n";
    cout << " 0) Logout\n";
    int c = readInt("Choose: ", 0, 6);
    if(c==0) break;
    switch(c){
      case 1: showRoutes(); break;
      case 2: bookTransportFlow(user.username); break;
      case 3: showHotels(); break;
      case 4: bookHotelFlow(user.username); break;
      case 5: showUserBookings(user.username); break;
      case 6: cancelBookingFlow(user.username); break;
    }
    pressEnter();
  }
}

static void adminMenu(const User& user){
  while(true){
    cout << "\n" << ansi::title("Admin Menu") << " (" << user.username << ")\n";
    cout << " 1) View Routes\n";
    cout << " 2) Add Route\n";
    cout << " 3) Remove Route\n";
    cout << " 4) View Hotels\n";
    cout << " 5) Add Hotel\n";
    cout << " 6) Remove Hotel\n";
    cout << " 7) View All Bookings + Revenue\n";
    cout << " 0) Logout\n";
    int c = readInt("Choose: ", 0, 7);
    if(c==0) break;
    vector<Route> routes; FileDB::loadRoutes(routes);
    vector<Hotel> hotels; FileDB::loadHotels(hotels);
    vector<BookingRow> bookings; FileDB::loadBookings(bookings);

    try{
      switch(c){
        case 1: AdminService::listRoutes(routes); break;
        case 2: {
          Route r;
          r.id = FileDB::nextId("R");
          cout << "Type (bus/train/flight): "; { string t; getline(cin,t); r.type = parse_transport(trim(t)); }
          r.origin = readLine("From: ");
          r.destination = readLine("To: ");
          r.date = readLine("Date (YYYY-MM-DD): ");
          r.time = readLine("Time (HH:MM): ");
          cout << "Price: "; cin >> r.price; cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Seats: "; cin >> r.seatsAvailable; cin.ignore(numeric_limits<streamsize>::max(), '\n');
          AdminService::addRoute(routes, r);
          FileDB::saveRoutes(routes);
          cout << ansi::ok("Route added.\n");
        } break;
        case 3: {
          AdminService::listRoutes(routes);
          string rid = readLine("Route ID to remove: ");
          if(AdminService::removeRoute(routes, rid)){ FileDB::saveRoutes(routes); cout << ansi::ok("Removed.\n"); }
          else cout << ansi::warn("Not found.\n");
        } break;
        case 4: AdminService::listHotels(hotels); break;
        case 5: {
          Hotel h;
          h.id = FileDB::nextId("H");
          h.name = readLine("Hotel Name: ");
          h.city = readLine("City: ");
          cout << "Price/Night: "; cin >> h.pricePerNight; cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Rooms: "; cin >> h.roomsAvailable; cin.ignore(numeric_limits<streamsize>::max(), '\n');
          cout << "Rating (0-5): "; cin >> h.rating; cin.ignore(numeric_limits<streamsize>::max(), '\n');
          AdminService::addHotel(hotels, h);
          FileDB::saveHotels(hotels);
          cout << ansi::ok("Hotel added.\n");
        } break;
        case 6: {
          AdminService::listHotels(hotels);
          string hid = readLine("Hotel ID to remove: ");
          if(AdminService::removeHotel(hotels, hid)){ FileDB::saveHotels(hotels); cout << ansi::ok("Removed.\n"); }
          else cout << ansi::warn("Not found.\n");
        } break;
        case 7: {
          cout << ansi::title("All Bookings") << "\n";
          for(const auto& b: bookings){
            cout << " - #" << b.id << " user:" << b.username << " [" << b.kind << "] ref:" << b.refId
                 << " qty:" << b.quantity << " amount:" << fixed << setprecision(2) << b.amount
                 << " status:" << (b.active?"Active":"Cancelled") << " at " << b.createdAt
                 << " via " << b.payMethod << "(" << b.payTxnId << ")\n";
          }
          cout << ansi::emph("Active Revenue: ") << fixed << setprecision(2) << AdminService::computeRevenue(bookings) << "\n";
        } break;
      }
    } catch(const exception& e){
      cout << ansi::err(string("Error: ") + e.what() + "\n");
    }
    pressEnter();
  }
}

static void ensureSeed(){
  // Ensure data dir exists and seed a few entries if empty
  vector<User> users;
  if(!FileDB::loadUsers(users) || users.empty()){
    users.push_back({"admin", AuthService::hashPassword("admin123"), true, "Administrator", "admin@example.com"});
    users.push_back({"alice", AuthService::hashPassword("alice123"), false, "Alice Johnson", "alice@example.com"});
    FileDB::saveUsers(users);
  }
  vector<Route> routes;
  if(!FileDB::loadRoutes(routes) || routes.empty()){
    routes.push_back({"R1001", TransportType::Bus, "NYC", "Boston", "2025-11-10", "09:00", 39.99, 40});
    routes.push_back({"R1002", TransportType::Train, "NYC", "DC", "2025-11-11", "08:30", 79.50, 80});
    routes.push_back({"R1003", TransportType::Flight, "SFO", "LAX", "2025-11-12", "14:15", 129.00, 120});
    FileDB::saveRoutes(routes);
  }
  vector<Hotel> hotels;
  if(!FileDB::loadHotels(hotels) || hotels.empty()){
    hotels.push_back({"H2001", "Grand Central Hotel", "NYC", 189.0, 15, 4.5});
    hotels.push_back({"H2002", "Harbor View Inn", "Boston", 159.0, 10, 4.2});
    hotels.push_back({"H2003", "Golden Gate Suites", "SF", 209.0, 12, 4.7});
    FileDB::saveHotels(hotels);
  }
  vector<BookingRow> bookings;
  if(!FileDB::loadBookings(bookings)){
    FileDB::saveBookings(bookings);
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  ensureSeed();
  cout << ansi::title("Welcome to Bookify Pro") << "\n";

  while(true){
    cout << "\nMain Menu\n";
    cout << " 1) Login\n";
    cout << " 2) Register\n";
    cout << " 0) Exit\n";
    int c = readInt("Choose: ", 0, 2);
    if(c==0){ cout << ansi::ok("Goodbye!\n"); break; }

    if(c==2){
      string u = readLine("Username: ");
      string p = readLine("Password: ");
      string n = readLine("Full Name: ");
      string e = readLine("Email: ");
      if(AuthService::registerUser(u,p,n,e)) cout << ansi::ok("Registered successfully. Please login.\n");
      else cout << ansi::err("Username already exists.\n");
      continue;
    }

    string u = readLine("Username: ");
    string p = readLine("Password: ");
    User user;
    if(!AuthService::login(u,p,user)){
      cout << ansi::err("Invalid credentials.\n"); 
      continue;
    }

    if(user.isAdmin) adminMenu(user);
    else userMenu(user);
  }

  return 0;
}
