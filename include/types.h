#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <algorithm>

enum class TransportType { Bus, Train, Flight };

inline std::string to_string(TransportType t){
  switch(t){
    case TransportType::Bus: return "Bus";
    case TransportType::Train: return "Train";
    case TransportType::Flight: return "Flight";
  }
  return "Bus";
}
inline TransportType parse_transport(const std::string& s){
  std::string k = s; 
  std::transform(k.begin(), k.end(), k.begin(), ::tolower);
  if(k == "bus") return TransportType::Bus;
  if(k == "train") return TransportType::Train;
  if(k == "flight") return TransportType::Flight;
  throw std::runtime_error("Invalid transport type: " + s);
}

struct Route {
  std::string id;
  TransportType type{};
  std::string origin;
  std::string destination;
  std::string date; // YYYY-MM-DD
  std::string time; // HH:MM
  double price{0.0};
  int seatsAvailable{0};
};

struct Hotel {
  std::string id;
  std::string name;
  std::string city;
  double pricePerNight{0.0};
  int roomsAvailable{0};
  double rating{0.0}; // 0-5
};

// utils
inline std::vector<std::string> split(const std::string& s, char delim='|'){
  std::vector<std::string> parts;
  std::string item;
  std::stringstream ss(s);
  while(std::getline(ss, item, delim)) parts.push_back(item);
  return parts;
}
inline std::string join(const std::vector<std::string>& v, char delim='|'){
  std::ostringstream oss;
  for(size_t i=0;i<v.size();++i){ if(i) oss<<delim; oss<<v[i]; }
  return oss.str();
}
inline std::string trim(std::string s){
  auto wsfront = std::find_if_not(s.begin(),s.end(),[](int c){return std::isspace(c);});
  auto wsback  = std::find_if_not(s.rbegin(),s.rend(),[](int c){return std::isspace(c);}).base();
  return (wsback<=wsfront ? std::string() : std::string(wsfront, wsback));
}
