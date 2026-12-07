# Vytron Fitness - Gym Membership Manager (Project Plan)

## Rules for the code
- One file only: `VytronGym.cpp`, split into clearly marked sections (one per feature).
- Allowed: loops, if/else, switch, 1D arrays, functions, strings, iomanip, fstream, ctime, windows.h (colors).
- Not used: pointers (except the single `localtime` call needed to read the date), classes, structs,
  vectors, lists, 2D arrays, dynamic memory (new/delete).
- Must compile as C++98 (Dev C++ 5.11 / TDM-GCC 4.9.2) and in Visual Studio (MSVC).

## Data files (folder `data/`, one record per line, fields separated by `|`)
| File | Fields |
|---|---|
| admins.txt | username, password, full name |
| plans.txt | plan id, name, monthly price, features (separated by `;`) |
| members.txt | id, name, gender, cnic, phone, email, password, plan id, months, start date, expiry date, join date |
| bills.txt | bill no, member id, plan id, months, amount, discount, late fee, total, issue date, due date, status, paid date, method |
| attendance.txt | record no, member id, date, check-in time, check-out time (`-` while inside) |
| settings.txt | late fee amount |

## Business rules
- Plans: Basic 3,000 / Standard 5,000 / Premium 8,000 / VIP 12,000 PKR per month.
- Durations: 1, 3, 6, 12 months with 0%, 5%, 10%, 15% discount.
- New member or renewal creates an UNPAID bill with a payment due date 7 days after issue.
- An unpaid bill past its due date gets the late fee (once) and blocks gym check-in.
- A membership past its expiry date is EXPIRED and blocks check-in until renewed.
- Email, phone and CNIC must be unique across members.
- Check-in/out can be done by the member or by an admin. Records left open from a past day are closed at 23:59.

## Menus
- Start: Admin login, Member login, About, Exit (3 wrong attempts sends you back).
- Admin: Dashboard, Members (add, list, search, view by id, edit, delete), Plans (view, price, features,
  add plan, renew/change member plan), Billing (all bills with filter, member bills, record payment,
  revenue summary, late fee), Attendance (check in, check out, in gym now, log by date, member history),
  Due dates (expiring soon, expired, overdue bills), Admin settings (change password, add admin, list admins).
- Member: Profile, My membership and what is included, My bills (and bill detail), Pay a bill,
  Renew/change plan, Check in/out, My attendance, Change password.

## Testing
- Compile with g++ (-std=c++98 -Wall -Wextra -pedantic) and MSVC (/W4 /sdl).
- Scripted input runs for every menu path, invalid input, duplicates, overdue and blocking rules,
  file save/reload.
