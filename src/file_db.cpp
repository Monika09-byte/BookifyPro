#include "file_db.h"
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <chrono>
#include <sstream>

using namespace std;

static const char DELIM='|';

string FileDB::basePath(){
  // local data folder
  return "data";
}
string FileDB::usersPath(){ return basePath() + "/users.txt"; }
string FileDB::routesPath(){ return basePath() + "/routes.txt"; }
string FileDB::hotelsPath(){ return basePath() + "/hotels.txt"; }
string FileDB::bookingsPath(){ return basePath() + "/bookings.txt"; }

bool FileDB::loadUsers(vector<User>& users){
  users.clear();
  ifstream in(usersPath());
  if(!in.good()) return false;
  string line;
  while(getline(in, line)){
    line = trim(line);
    if(line.empty()) continue;
    auto p = split(line, DELIM);
    if(p.size() < 5) continue;
    User u{p[0], p[1], p[2]=="1", p[3], p[4]};
    users.push_back(u);
  }
  return true;
}
bool FileDB::saveUsers(const vector<User>& users){
  filesystem::create_directories(basePath());
  ofstream out(usersPath(), ios::trunc);
  if(!out.good()) return false;
  for(const auto& u : users){
    vector<string> row{
      u.username, u.passwordHash, u.isAdmin? "1":"0", u.fullName, u.email
    };
    out << join(row, DELIM) << "\n";
  }
  return true;
}

bool FileDB::loadRoutes(vector<Route>& routes){
  routes.clear();
  ifstream in(routesPath());
  if(!in.good()) return false;
  string line;
  while(getline(in, line)){
    line = trim(line);
    if(line.empty()) continue;
    auto p = split(line, DELIM);
    if(p.size() < 8) continue;
    Route r;
    r.id = p[0];
    r.type = parse_transport(p[1]);
    r.origin = p[2];
    r.destination = p[3];
    r.date = p[4];
    r.time = p[5];
    r.price = stod(p[6]);
    r.seatsAvailable = stoi(p[7]);
    routes.push_back(r);
  }
  return true;
}
bool FileDB::saveRoutes(const vector<Route>& routes){
  filesystem::create_directories(basePath());
  ofstream out(routesPath(), ios::trunc);
  if(!out.good()) return false;
  for(const auto& r : routes){
    vector<string> row{
      r.id, to_string(r.type), r.origin, r.destination, r.date, r.time,
      to_string(r.price), to_string(r.seatsAvailable)
    };
    out << join(row, DELIM) << "\n";
  }
  return true;
}

bool FileDB::loadHotels(vector<Hotel>& hotels){
  hotels.clear();
  ifstream in(hotelsPath());
  if(!in.good()) return false;
  string line;
  while(getline(in, line)){
    line = trim(line);
    if(line.empty()) continue;
    auto p = split(line, DELIM);
    if(p.size() < 6) continue;
    Hotel h;
    h.id = p[0];
    h.name = p[1];
    h.city = p[2];
    h.pricePerNight = stod(p[3]);
    h.roomsAvailable = stoi(p[4]);
    h.rating = stod(p[5]);
    hotels.push_back(h);
  }
  return true;
}
bool FileDB::saveHotels(const vector<Hotel>& hotels){
  filesystem::create_directories(basePath());
  ofstream out(hotelsPath(), ios::trunc);
  if(!out.good()) return false;
  for(const auto& h : hotels){
    vector<string> row{
      h.id, h.name, h.city, to_string(h.pricePerNight),
      to_string(h.roomsAvailable), to_string(h.rating)
    };
    out << join(row, DELIM) << "\n";
  }
  return true;
}

bool FileDB::loadBookings(vector<BookingRow>& rows){
  rows.clear();
  ifstream in(bookingsPath());
  if(!in.good()) return false;
  string line;
  while(getline(in, line)){
    line = trim(line);
    if(line.empty()) continue;
    auto p = split(line, DELIM);
    if(p.size() < 10) continue;
    BookingRow r;
    r.id = p[0];
    r.username = p[1];
    r.kind = p[2];
    r.refId = p[3];
    r.quantity = stoi(p[4]);
    r.amount = stod(p[5]);
    r.active = (p[6] == "1");
    r.createdAt = p[7];
    r.payMethod = p[8];
    r.payTxnId = p[9];
    rows.push_back(r);
  }
  return true;
}
bool FileDB::saveBookings(const vector<BookingRow>& rows){
  filesystem::create_directories(basePath());
  ofstream out(bookingsPath(), ios::trunc);
  if(!out.good()) return false;
  for(const auto& r : rows){
    vector<string> row{
      r.id, r.username, r.kind, r.refId, to_string(r.quantity),
      to_string(r.amount), r.active? "1":"0", r.createdAt, r.payMethod, r.payTxnId
    };
    out << join(row, DELIM) << "\n";
  }
  return true;
}

string FileDB::now(){
  using namespace std::chrono;
  auto t = system_clock::now();
  std::time_t tt = system_clock::to_time_t(t);
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &tt);
#else
  localtime_r(&tt, &tm);
#endif
  char buf[20];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
  return buf;
}
string FileDB::nextId(const std::string& prefix){
  static unsigned long counter = 1000;
  return prefix + std::to_string(counter++);
}
