# Bookify Pro: Transport & Stay Reservation Suite (C++ Console)

A production-style, modular C++ OOP console application that unifies transport booking (bus/train/flight) and hotel reservations with persistent file storage and an ANSI-styled UI.

## Features
- Users: Register, login, view profile, view booking history.
- Transport: Browse routes, book seats, view/cancel bookings.
- Hotels: Browse hotels, book stays, view/cancel bookings.
- Payments: Abstract Payment with UPI and Card implementations (simulated).
- Admin: Manage routes/hotels, view all bookings and revenue.
- Persistence: Plain-text files in `data/` with safe parsing and writes.
- OOP: Inheritance, polymorphism, encapsulation, exceptions, STL containers.

## File Structure
\`\`\`
include/
  admin.h
  ansi.h
  booking.h
  file_db.h
  payment.h
  types.h
  user.h
src/
  admin.cpp
  booking.cpp
  file_db.cpp
  main.cpp
  payment.cpp
  user.cpp
data/
  bookings.txt
  hotels.txt
  routes.txt
  users.txt
\`\`\`

## Build
Use any C++17+ compiler. Example with g++:
\`\`\`
g++ -std=gnu++17 -O2 -Wall -Wextra -Iinclude \
  src/main.cpp src/file_db.cpp src/user.cpp src/payment.cpp src/booking.cpp src/admin.cpp \
  -o bookify_pro
\`\`\`

## Run
\`\`\`
./bookify_pro
\`\`\`

Sample credentials:
- Admin: username `admin`, password `admin123`
- User:  username `alice`, password `alice123`

## Notes
- This is a console app with ANSI color output. If colors don’t show, your terminal may need ANSI support.
- Data files are simple, human-editable. Keep delimiter `|` intact. Backup files before manual edits.
