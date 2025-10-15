#pragma once
#include <vector>
#include "types.h"
#include "file_db.h"

class AdminService {
public:
  static void listRoutes(const std::vector<Route>& routes);
  static void addRoute(std::vector<Route>& routes, const Route& r);
  static bool removeRoute(std::vector<Route>& routes, const std::string& routeId);

  static void listHotels(const std::vector<Hotel>& hotels);
  static void addHotel(std::vector<Hotel>& hotels, const Hotel& h);
  static bool removeHotel(std::vector<Hotel>& hotels, const std::string& hotelId);

  static double computeRevenue(const std::vector<BookingRow>& bookings);
};
