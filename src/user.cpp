#include "user.h"
#include "file_db.h"
#include <vector>
#include <functional>
#include <algorithm>

using namespace std;

string AuthService::hashPassword(const string& password){
  // Simple std::hash (not cryptographically secure)
  return to_string(std::hash<string>{}(password));
}

bool AuthService::registerUser(const string& username,
                               const string& password,
                               const string& fullName,
                               const string& email){
  vector<User> users;
  FileDB::loadUsers(users);
  auto it = find_if(users.begin(), users.end(), [&](const User& u){ return u.username == username; });
  if(it != users.end()) return false;
  User u{username, hashPassword(password), false, fullName, email};
  users.push_back(u);
  return FileDB::saveUsers(users);
}

bool AuthService::login(const string& username,
                        const string& password,
                        User& outUser){
  vector<User> users;
  FileDB::loadUsers(users);
  auto it = find_if(users.begin(), users.end(), [&](const User& u){ return u.username == username; });
  if(it == users.end()) return false;
  if(it->passwordHash != hashPassword(password)) return false;
  outUser = *it;
  return true;
}
