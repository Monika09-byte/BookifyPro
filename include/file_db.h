#pragma once
#include <string>
#include <vector>
#include "types.h"
#include "user.h"

struct BookingRow {
  std::string id;
  std::string username;
  std::string kind;     // Transport or Hotel
  std::string refId;    // routeId or hotelId
  int quantity{1};      // seats or nights
  double amount{0.0};
  bool active{true};
  std::string createdAt;
  std::string payMethod; // UPI/CARD
  std::string payTxnId;
};

class FileDB {
public:
  static bool loadUsers(std::vector<User>& users);
  static bool saveUsers(const std::vector<User>& users);

  static bool loadRoutes(std::vector<Route>& routes);
  static bool saveRoutes(const std::vector<Route>& routes);

  static bool loadHotels(std::vector<Hotel>& hotels);
  static bool saveHotels(const std::vector<Hotel>& hotels);

  static bool loadBookings(std::vector<BookingRow>& rows);
  static bool saveBookings(const std::vector<BookingRow>& rows);

  static std::string now();
  static std::string nextId(const std::string& prefix);

  // Paths
  static std::string usersPath();
  static std::string routesPath();
  static std::string hotelsPath();
  static std::string bookingsPath();

private:
  static std::string basePath();
};
