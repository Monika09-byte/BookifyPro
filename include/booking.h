#pragma once
#include <string>
#include <memory>
#include "types.h"

class Payment;

class Booking {
protected:
  std::string id_;
  std::string username_;
  double amount_{0.0};
  bool active_{true};
  std::string createdAt_;
  std::string payMethod_;
  std::string payTxnId_;
public:
  virtual ~Booking() = default;

  virtual bool book(std::unique_ptr<Payment> payment) = 0;
  virtual bool cancel() = 0;
  virtual std::string summary() const = 0;

  std::string id() const { return id_; }
  std::string username() const { return username_; }
  bool active() const { return active_; }
  double amount() const { return amount_; }
  std::string createdAt() const { return createdAt_; }
  std::string payMethod() const { return payMethod_; }
  std::string payTxnId() const { return payTxnId_; }
};

class TransportBooking : public Booking {
  std::string routeId_;
  int seats_{1};
public:
  TransportBooking(const std::string& bookingId,
                   const std::string& username,
                   const std::string& routeId,
                   int seats);
  bool book(std::unique_ptr<Payment> payment) override;
  bool cancel() override;
  std::string summary() const override;
  std::string routeId() const { return routeId_; }
  int seats() const { return seats_; }
};

class HotelBooking : public Booking {
  std::string hotelId_;
  int nights_{1};
public:
  HotelBooking(const std::string& bookingId,
               const std::string& username,
               const std::string& hotelId,
               int nights);
  bool book(std::unique_ptr<Payment> payment) override;
  bool cancel() override;
  std::string summary() const override;
  std::string hotelId() const { return hotelId_; }
  int nights() const { return nights_; }
};
