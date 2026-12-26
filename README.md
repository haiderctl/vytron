# Vytron Fitness - Gym Membership Manager

A console based gym management system written in C++ for a Programming Fundamentals (PF) course.
It manages members, membership plans, bills, payments, due dates and daily check-in / check-out.
All data is saved in text files.

The whole program is **one file**: `VytronGym.cpp`, divided into 5 parts and 20 clearly marked sections
(search for `PART` or `SECTION` inside the file).

It only uses PF topics: loops, if/else, switch, 1D arrays, functions, strings, `iomanip`, `fstream`,
`ctime` and `windows.h` (for colors). No classes, structs, pointers, vectors or 2D arrays.

The full project document is in [`docs/Vytron_Gym_Project_Document.pdf`](docs/Vytron_Gym_Project_Document.pdf).

---

## Project files

```
vytron/
├── VytronGym.cpp            <- the whole program
├── data/                    <- data files (must sit next to the program when it runs)
│   ├── admins.txt
│   ├── members.txt          <- 25 sample members
│   ├── plans.txt
│   ├── bills.txt
│   ├── attendance.txt
│   └── settings.txt
└── docs/
    ├── Vytron_Gym_Project_Document.pdf
    ├── document_source.html <- source of the PDF
    └── PLAN.md
```

Each data file is written as an aligned table (using `setw`), so it is easy to read in Notepad:

```
# No.   | Member  | Date       | Check In | Check Out
#-------+---------+------------+----------+----------
1       | 1005    | 2026-11-08 | 08:59    | 10:46
2       | 1021    | 2026-11-08 | 10:22    | 11:13
```

> **Important:** the program looks for the `data` folder in the folder it is **run from**.
> If it says "No members found", the `data` folder is not in the right place (see the steps below).
> If the `data` folder is missing completely, the program still starts with a default admin and
> the default plans, but with no members.

---

## Step 1: Get the code

```
git clone https://github.com/haiderctl/vytron.git
```

Or on GitHub click **Code > Download ZIP** and unzip it.

---

## Step 2: Run it

### Option A: Dev C++ (easiest)

1. Open Dev C++.
2. **File > Open** and choose `VytronGym.cpp` from the cloned `vytron` folder.
3. Press **F11** (Compile & Run).

Dev C++ creates `VytronGym.exe` in the same folder as the `.cpp` file, so the `data` folder is
found automatically.

### Option B: Visual Studio

1. **Create a new project > Empty Project (C++)** and give it any name.
2. Copy `VytronGym.cpp` **and** the `data` folder into the project folder
   (the folder that contains the `.vcxproj` file).
3. In **Solution Explorer**, right click **Source Files > Add > Existing Item** and pick `VytronGym.cpp`.
4. Press **Ctrl + F5** (Start Without Debugging).

Instead of copying the `data` folder you can also point Visual Studio at the cloned folder:
**Project > Properties > Debugging > Working Directory** = path of the cloned `vytron` folder.

### Option C: Command line (MinGW / g++)

```
cd vytron
g++ VytronGym.cpp -o VytronGym.exe
VytronGym.exe
```

### Windows "this app has been blocked" message

Windows 11 **Smart App Control** blocks any new `.exe` that is not signed, including programs you
compile yourself. If Windows blocks `VytronGym.exe`, turn it off in
**Windows Security > App & browser control > Smart App Control** (note: Windows cannot turn it back
on without a reset), or run the project on a PC where it is off.

---

## Step 3: Log in with the sample accounts

| Role | Login | Password |
|---|---|---|
| Admin | `admin` | `admin123` |
| Admin | `frontdesk` | `desk1234` |
| Member | member ID (e.g. `1001`) or email (e.g. `ahmed.raza@gmail.com`) | first name + `123` (e.g. `ahmed123`) |

Some sample members to try:

| ID | Name | Password | Situation |
|---|---|---|---|
| 1001 | Ahmed Raza | `ahmed123` | Active, bills paid |
| 1017 | Omer Farooq | `omer123` | Has an unpaid bill (not late yet) |
| 1018 | Mahnoor Aslam | `mahnoor123` | **Blocked**: overdue bill with late fee |
| 1021 | Talha Zafar | `talha123` | **Expired** membership |
| 1024 | Rabia Saleem | `rabia123` | Membership ends within 7 days |

The sample data was created on **08-Dec-2026**. Statuses (active, expired, overdue) are worked out
from the computer's date, so they will change as time passes, just like in a real gym.

---

## Features

**Admins**
- Dashboard with member, attendance and money totals
- Register, view, search, edit and delete members (email, phone and CNIC must be unique)
- View plans, change prices, edit features, add plans, renew or change a member's plan
- Bills: all / paid / unpaid / overdue lists, record payments (cash, card, online),
  save receipts to `data/receipts/`, revenue summary, change the late fee
- Attendance: check in / check out, who is in the gym now, log by date, member history
- Due dates: ending in 7 days, expired, overdue bills, all members sorted by due date
- Admin settings: change password, add admins, list admins

**Members**
- Profile, membership details and what the plan includes
- Previous and current bills, bill details and receipt files
- Pay bills, renew or change plan
- Check in / check out and attendance history
- Change password

**Rules**
- Discounts: 3 months 5%, 6 months 10%, 12 months 15%
- Bills must be paid within 7 days. After that a late fee (Rs. 500 by default) is added and
  check-in is blocked until the bill is paid.
- Check-in is also blocked when the membership has expired.
