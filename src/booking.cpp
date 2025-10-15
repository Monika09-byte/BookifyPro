#include "booking.h"
#include "payment.h"
#include "file_db.h"
#include "ansi.h"
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

static bool findRoute(const string& id, Route& out){
  vector<Route> routes;
  FileDB::loadRoutes(routes);
  auto it = find_if(routes.begin(), routes.end(), [&](const Route& r){return r.id == id;});
  if(it == routes.end()) return false;
  out = *it; return true;
}
static bool updateRouteSeats(const string& id, int delta){
  vector<Route> routes;
  if(!FileDB::loadRoutes(routes)) return false;
  bool ok=false;
  for(auto& r: routes){
    if(r.id == id){
      if(r.seatsAvailable + delta < 0) return false;
      r.seatsAvailable += delta;
      ok=true;
      break;
    }
  }
  if(!ok) return false;
  return FileDB::saveRoutes(routes);
}

static bool findHotel(const string& id, Hotel& out){
  vector<Hotel> hotels;
  FileDB::loadHotels(hotels);
  auto it = find_if(hotels.begin(), hotels.end(), [&](const Hotel& h){return h.id == id;});
  if(it == hotels.end()) return false;
  out = *it; return true;
}
static bool updateHotelRooms(const string& id, int delta){
  vector<Hotel> hotels;
  if(!FileDB::loadHotels(hotels)) return false;
  bool ok=false;
  for(auto& h: hotels){
    if(h.id == id){
      if(h.roomsAvailable + delta < 0) return false;
      h.roomsAvailable += delta;
      ok=true;
      break;
    }
  }
  if(!ok) return false;
  return FileDB::saveHotels(hotels);
}

TransportBooking::TransportBooking(const string& bookingId,
                                   const string& username,
                                   const string& routeId,
                                   int seats){
  id_ = bookingId;
  username_ = username;
  routeId_ = routeId;
  seats_ = max(1, seats);
  createdAt_ = FileDB::now();
}
bool TransportBooking::book(unique_ptr<Payment> payment){
  Route r{};
  if(!findRoute(routeId_, r)) throw runtime_error("Route not found");
  if(r.seatsAvailable < seats_) throw runtime_error("Insufficient seats");
  amount_ = r.price * seats_;
  payment->setAmount(amount_);
  if(!payment->pay()) return false;
  if(!updateRouteSeats(routeId_, -seats_)) return false;

  payMethod_ = payment->method();
  payTxnId_ = payment->transactionId();

  vector<BookingRow> rows; FileDB::loadBookings(rows);
  rows.push_back({
    id_, username_, "Transport", routeId_, seats_, amount_, true, createdAt_, payMethod_, payTxnId_
  });
  return FileDB::saveBookings(rows);
}
bool TransportBooking::cancel(){
  vector<BookingRow> rows; FileDB::loadBookings(rows);
  bool ok=false;
  for(auto& b: rows){
    if(b.id == id_ && b.active){
      b.active = false;
      ok=true;
      break;
    }
  }
  if(!ok) return false;
  if(!FileDB::saveBookings(rows)) return false;
  // return seats back
  if(!updateRouteSeats(routeId_, seats_)) return false;
  active_ = false;
  return true;
}
string TransportBooking::summary() const{
  stringstream ss;
  ss << "[Transport] #" << id_ << " route:" << routeId_
     << " seats:" << seats_ << " amount:" << fixed << setprecision(2) << amount_
     << " status:" << (active_?"Active":"Cancelled")
     << " at " << createdAt_ << " via " << payMethod_ << "(" << payTxnId_ << ")";
  return ss.str();
}

HotelBooking::HotelBooking(const string& bookingId,
                           const string& username,
                           const string& hotelId,
                           int nights){
  id_ = bookingId;
  username_ = username;
  hotelId_ = hotelId;
  nights_ = max(1, nights);
  createdAt_ = FileDB::now();
}
bool HotelBooking::book(unique_ptr<Payment> payment){
  Hotel h{};
  if(!findHotel(hotelId_, h)) throw runtime_error("Hotel not found");
  if(h.roomsAvailable < 1) throw runtime_error("No rooms available");
  amount_ = h.pricePerNight * nights_;
  payment->setAmount(amount_);
  if(!payment->pay()) return false;
  if(!updateHotelRooms(hotelId_, -1)) return false;

  payMethod_ = payment->method();
  payTxnId_ = payment->transactionId();

  vector<BookingRow> rows; FileDB::loadBookings(rows);
  rows.push_back({
    id_, username_, "Hotel", hotelId_, nights_, amount_, true, createdAt_, payMethod_, payTxnId_
  });
  return FileDB::saveBookings(rows);
}
bool HotelBooking::cancel(){
  vector<BookingRow> rows; FileDB::loadBookings(rows);
  bool ok=false;
  for(auto& b: rows){
    if(b.id == id_ && b.active){
      b.active = false;
      ok=true;
      break;
    }
  }
  if(!ok) return false;
  if(!FileDB::saveBookings(rows)) return false;
  // return room to inventory
  if(!updateHotelRooms(hotelId_, +1)) return false;
  active_ = false;
  return true;
}
string HotelBooking::summary() const{
  stringstream ss;
  ss << "[Hotel] #" << id_ << " hotel:" << hotelId_
     << " nights:" << nights_ << " amount:" << fixed << setprecision(2) << amount_
     << " status:" << (active_?"Active":"Cancelled")
     << " at " << createdAt_ << " via " << payMethod_ << "(" << payTxnId_ << ")";
  return ss.str();
}
