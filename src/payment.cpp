#include "payment.h"
#include <random>
#include <sstream>

using namespace std;

string Payment::genTxnId(){
  static random_device rd;
  static mt19937 rng(rd());
  uniform_int_distribution<int> dist(100000, 999999);
  stringstream ss;
  ss << "TXN" << dist(rng);
  return ss.str();
}

bool UPIPayment::pay(){
  if(amount_ <= 0) return false;
  // Simulate success
  transactionId_ = genTxnId();
  return true;
}

CardPayment::CardPayment(const std::string& cardNumber){
  // store last 4 only
  if(cardNumber.size() >= 4) cardLast4_ = cardNumber.substr(cardNumber.size()-4);
  else cardLast4_ = cardNumber;
}
bool CardPayment::pay(){
  if(amount_ <= 0) return false;
  // Simulate success
  transactionId_ = genTxnId();
  return true;
}
