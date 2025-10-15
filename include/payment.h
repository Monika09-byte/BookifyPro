#pragma once
#include <string>

class Payment {
protected:
  double amount_{0.0};
  std::string transactionId_;
public:
  virtual ~Payment() = default;
  virtual bool pay() = 0;
  virtual std::string method() const = 0;

  void setAmount(double amt){ amount_ = amt; }
  double amount() const { return amount_; }
  std::string transactionId() const { return transactionId_; }

protected:
  static std::string genTxnId();
};

class UPIPayment : public Payment {
  std::string upiId_;
public:
  explicit UPIPayment(std::string upiId): upiId_(std::move(upiId)){}
  bool pay() override;
  std::string method() const override { return "UPI"; }
};

class CardPayment : public Payment {
  std::string cardLast4_;
public:
  explicit CardPayment(const std::string& cardNumber);
  bool pay() override;
  std::string method() const override { return "CARD"; }
};
