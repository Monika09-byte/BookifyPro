#include "admin.h"
#include "ansi.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

void AdminService::listRoutes(const vector<Route>& routes){
  cout << ansi::title("Routes") << "\n";
  cout << left << setw(8) << "ID" << setw(8) << "Type" << setw(14) << "From" << setw(14) << "To"
       << setw(12) << "Date" << setw(8) << "Time" << setw(10) << "Price" << setw(8) << "Seats" << "\n";
  for(const auto& r : routes){
    cout << left << setw(8) << r.id << setw(8) << to_string(r.type) << setw(14) << r.origin
         << setw(14) << r.destination << setw(12) << r.date << setw(8) << r.time
         << setw(10) << fixed << setprecision(2) << r.price << setw(8) << r.seatsAvailable << "\n";
  }
}

void AdminService::addRoute(vector<Route>& routes, const Route& r){
  auto it = find_if(routes.begin(), routes.end(), [&](const Route& x){return x.id==r.id;});
  if(it != routes.end()) throw runtime_error("Route ID exists");
  routes.push_back(r);
}

bool AdminService::removeRoute(vector<Route>& routes, const string& routeId){
  auto n = routes.size();
  routes.erase(remove_if(routes.begin(), routes.end(), [&](const Route& r){return r.id==routeId;}), routes.end());
  return routes.size() != n;
}

void AdminService::listHotels(const vector<Hotel>& hotels){
  cout << ansi::title("Hotels") << "\n";
  cout << left << setw(8) << "ID" << setw(22) << "Name" << setw(14) << "City"
       << setw(10) << "Price" << setw(8) << "Rooms" << setw(8) << "Rating" << "\n";
  for(const auto& h : hotels){
    cout << left << setw(8) << h.id << setw(22) << h.name << setw(14) << h.city
         << setw(10) << fixed << setprecision(2) << h.pricePerNight
         << setw(8) << h.roomsAvailable << setw(8) << h.rating << "\n";
  }
}

void AdminService::addHotel(vector<Hotel>& hotels, const Hotel& h){
  auto it = find_if(hotels.begin(), hotels.end(), [&](const Hotel& x){return x.id==h.id;});
  if(it != hotels.end()) throw runtime_error("Hotel ID exists");
  hotels.push_back(h);
}

bool AdminService::removeHotel(vector<Hotel>& hotels, const string& hotelId){
  auto n = hotels.size();
  hotels.erase(remove_if(hotels.begin(), hotels.end(), [&](const Hotel& h){return h.id==hotelId;}), hotels.end());
  return hotels.size() != n;
}

double AdminService::computeRevenue(const vector<BookingRow>& bookings){
  double total=0.0;
  for(const auto& b : bookings){
    if(b.active) total += b.amount;
  }
  return total;
}
