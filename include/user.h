#pragma once
#include <string>

struct User {
  std::string username;
  std::string passwordHash; // simple hash, not cryptographically secure
  bool isAdmin{false};
  std::string fullName;
  std::string email;
};

class AuthService {
public:
  // returns true on success; on register failure (duplicate), returns false
  static bool registerUser(const std::string& username,
                           const std::string& password,
                           const std::string& fullName,
                           const std::string& email);

  // returns true and fills out user on success
  static bool login(const std::string& username,
                    const std::string& password,
                    User& outUser);

  // simplistic hash
  static std::string hashPassword(const std::string& password);
};
