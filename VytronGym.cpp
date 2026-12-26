/*
================================================================================
    VYTRON FITNESS - GYM MEMBERSHIP MANAGER
    Programming Fundamentals (PF) Semester Project
--------------------------------------------------------------------------------
    What this program does:
      - Admins and members log in with their own accounts.
      - Admins register, edit, delete, search and view members.
      - Membership plans with prices, features and discounts for longer plans.
      - A bill is created for every new membership or renewal.
        An unpaid bill after its due date gets a late fee and blocks check-in.
      - Members can see their membership, what it includes, their bills,
        pay bills, renew, and check in / check out.
      - Check-in and check-out record of who came to the gym and when.
      - Everything is saved in text files inside the "data" folder.

    Concepts used : loops, if/else, switch, 1D arrays (parallel arrays),
                    functions, strings, iomanip, fstream, ctime,
                    windows.h (console colors).
    Not used      : classes, structs, vectors, lists, 2D arrays, new/delete.

    Runs in       : Visual Studio and Dev C++ on Windows.

    FILE LAYOUT (search for "PART" or "SECTION" to jump)

    PART 1 : Libraries, data, text, dates, screen and input
      SECTION 1  : Libraries and constants
      SECTION 2  : Global data (parallel arrays)
      SECTION 3  : String helpers
      SECTION 4  : Date and time helpers
      SECTION 5  : Screen, color and message helpers
      SECTION 6  : Safe input helpers

    PART 2 : Validation, searching and file handling
      SECTION 7  : Validation helpers
      SECTION 8  : Search and status helpers
      SECTION 9  : File handling (load and save)

    PART 3 : Plans, billing and renewal
      SECTION 10 : Membership plans
      SECTION 11 : Billing
      SECTION 12 : Renew / change membership

    PART 4 : Attendance and member management
      SECTION 13 : Attendance (check in / check out)
      SECTION 14 : Member management (admin)

    PART 5 : Due dates, dashboard, menus and login
      SECTION 15 : Due dates and alerts
      SECTION 16 : Dashboard and admin settings
      SECTION 17 : Admin panel
      SECTION 18 : Member panel
      SECTION 19 : Login screens and main menu
      SECTION 20 : main()
================================================================================
*/

// ############################################################################
// ############################################################################
//   PART 1 OF 5 : LIBRARIES, DATA, TEXT, DATES, SCREEN AND INPUT
// ############################################################################
// ############################################################################

// ============================================================================
// SECTION 1 : LIBRARIES AND CONSTANTS
// ============================================================================

// Lets Visual Studio accept localtime() without showing a "not safe" error.
#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>   // console colors, window title, creating folders
#include <iostream>    // cin, cout
#include <iomanip>     // setw, left, right
#include <fstream>     // ifstream, ofstream (reading and writing files)
#include <string>      // string
#include <cstdlib>     // system("cls"), exit()
#include <ctime>       // today's date and the current time

using namespace std;

// Maximum number of records the arrays can hold
const int MAX_MEMBERS    = 500;
const int MAX_BILLS      = 5000;
const int MAX_ATTENDANCE = 10000;
const int MAX_PLANS      = 10;
const int MAX_ADMINS     = 20;
const int MAX_FIELDS     = 16;    // most fields one line of a file can have
const int MAX_FEATURES   = 10;    // most features one plan can have
const int MAX_LINES      = 30;    // most lines in one printed receipt

// Screen settings
const int SCREEN_WIDTH = 90;      // width of lines and headers
const int PAGE_SIZE    = 15;      // rows shown before asking to continue

// Business rules
const int GRACE_DAYS       = 7;   // days to pay a bill after it is issued
const int DEFAULT_LATE_FEE = 500; // late fee when settings file is missing
const int FIRST_MEMBER_ID  = 1001;
const int FIRST_BILL_NO    = 5001;

// Membership durations and the discount for each one
const int DURATION_COUNT = 4;
const int DURATION_MONTHS[DURATION_COUNT]   = {1, 3, 6, 12};
const int DURATION_DISCOUNT[DURATION_COUNT] = {0, 5, 10, 15};   // percent

// Data files
const string DATA_FOLDER     = "data";
const string RECEIPT_FOLDER  = "data/receipts";
const string ADMINS_FILE     = "data/admins.txt";
const string PLANS_FILE      = "data/plans.txt";
const string MEMBERS_FILE    = "data/members.txt";
const string BILLS_FILE      = "data/bills.txt";
const string ATTENDANCE_FILE = "data/attendance.txt";
const string SETTINGS_FILE   = "data/settings.txt";

// Console colors (Windows color codes)
const int COLOR_NORMAL  = 7;    // light grey
const int COLOR_DIM     = 8;    // dark grey
const int COLOR_SUCCESS = 10;   // green
const int COLOR_TITLE   = 11;   // light cyan
const int COLOR_ERROR   = 12;   // red
const int COLOR_ACCENT  = 13;   // pink
const int COLOR_WARNING = 14;   // yellow
const int COLOR_BRIGHT  = 15;   // white

const string MONTH_NAMES[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};


// ============================================================================
// SECTION 2 : GLOBAL DATA (PARALLEL ARRAYS)
// ----------------------------------------------------------------------------

// Each record is spread across several arrays that share the same index.
// Example: memName[3], memPhone[3] and memEmail[3] all belong to member 3.
// ============================================================================

// ----- Admin accounts -----
int    adminCount = 0;
string adminUser[MAX_ADMINS];
string adminPass[MAX_ADMINS];
string adminName[MAX_ADMINS];

// ----- Membership plans -----
int    planCount = 0;
int    planId[MAX_PLANS];
string planName[MAX_PLANS];
int    planPrice[MAX_PLANS];        // price for one month
string planFeatures[MAX_PLANS];     // features separated by ';'

// ----- Members -----
int    memberCount = 0;
int    memId[MAX_MEMBERS];
string memName[MAX_MEMBERS];
string memGender[MAX_MEMBERS];
string memCnic[MAX_MEMBERS];
string memPhone[MAX_MEMBERS];
string memEmail[MAX_MEMBERS];
string memPass[MAX_MEMBERS];
int    memPlan[MAX_MEMBERS];        // plan id
int    memMonths[MAX_MEMBERS];      // length of the current membership
string memStart[MAX_MEMBERS];       // current membership start date
string memExpiry[MAX_MEMBERS];      // due date of the next payment
string memJoin[MAX_MEMBERS];        // first day at the gym

// ----- Bills -----
int    billCount = 0;
int    billNo[MAX_BILLS];
int    billMember[MAX_BILLS];
int    billPlan[MAX_BILLS];
int    billMonths[MAX_BILLS];
int    billAmount[MAX_BILLS];       // price x months
int    billDiscount[MAX_BILLS];
int    billLate[MAX_BILLS];
int    billTotal[MAX_BILLS];        // amount - discount + late fee
string billIssue[MAX_BILLS];
string billDue[MAX_BILLS];
string billStatus[MAX_BILLS];       // PAID or UNPAID
string billPaidOn[MAX_BILLS];       // date or "-"
string billMethod[MAX_BILLS];       // Cash, Card, Online or "-"

// ----- Attendance (gym visits) -----
int    attCount = 0;
int    attNo[MAX_ATTENDANCE];
int    attMember[MAX_ATTENDANCE];
string attDate[MAX_ATTENDANCE];
string attIn[MAX_ATTENDANCE];
string attOut[MAX_ATTENDANCE];      // "-" while the member is still inside

// ----- Settings -----
int lateFeeAmount = DEFAULT_LATE_FEE;

// Number of broken lines found while loading files
int loadProblems = 0;


// ============================================================================
// SECTION 3 : STRING HELPERS
// ============================================================================

// Removes spaces, tabs and line breaks from both ends of a string.
string trim(string text) {
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' ||
                            text[start] == '\r' || text[start] == '\n')) {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' ||
                            text[end] == '\r' || text[end] == '\n')) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return text.substr(start, end - start + 1);
}

// Changes all capital letters in the text to small letters.
string toLowerCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = (char)(text[i] + 32);
        }
    }
    return text;
}

// Changes all small letters in the text to capital letters.
string toUpperCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
    }
    return text;
}

// True if the character is a letter from a to z (small or capital).
bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// True if the character is a digit from 0 to 9.
bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

// True if the text is not empty and every character is a digit.
bool isAllDigits(string text) {
    if (text.length() == 0) {
        return false;
    }
    for (int i = 0; i < (int)text.length(); i++) {
        if (!isDigit(text[i])) {
            return false;
        }
    }
    return true;
}

// Turns a number into text, for example 1500 becomes "1500".
string intToStr(int number) {
    if (number == 0) {
        return "0";
    }
    bool negative = false;
    if (number < 0) {
        negative = true;
        number = -number;
    }
    string result = "";
    while (number > 0) {
        char digit = (char)('0' + number % 10);
        result = digit + result;
        number = number / 10;
    }
    if (negative) {
        result = "-" + result;
    }
    return result;
}

// Turns text into a number. Returns -1 if the text is not a valid
// positive whole number (this keeps the program safe from bad input).
int strToInt(string text) {
    if (!isAllDigits(text) || text.length() > 9) {
        return -1;
    }
    int value = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        value = value * 10 + (text[i] - '0');
    }
    return value;
}

// Adds zeros at the front, for example (7, 2) becomes "07".
string padNumber(int number, int width) {
    string text = intToStr(number);
    while ((int)text.length() < width) {
        text = "0" + text;
    }
    return text;
}

// Shows money with commas, for example 12000 becomes "Rs. 12,000".
string formatMoney(int amount) {
    int positive = amount;
    if (positive < 0) {
        positive = -positive;
    }
    string digits = intToStr(positive);
    string result = "";
    int count = 0;
    for (int i = (int)digits.length() - 1; i >= 0; i--) {
        result = digits[i] + result;
        count++;
        if (count % 3 == 0 && i > 0) {
            result = "," + result;
        }
    }
    if (amount < 0) {
        result = "-" + result;
    }
    return "Rs. " + result;
}

// Text like "1 month" or "3 months".
string monthsText(int months) {
    if (months == 1) {
        return "1 month";
    }
    return intToStr(months) + " months";
}

// Shortens text so it fits in a table column of the given width.
string fitText(string text, int width) {
    if ((int)text.length() < width) {
        return text;
    }
    return text.substr(0, width - 4) + "...";
}

// True if "search" is found anywhere inside "text" (capital letters ignored).
bool containsText(string text, string search) {
    return toLowerCase(text).find(toLowerCase(search)) != string::npos;
}

// Splits a line like "a|b|c" into parts. Returns how many parts it found.
int splitLine(string line, char separator, string parts[], int maxParts) {
    int count = 0;
    string current = "";
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] == separator) {
            if (count < maxParts) {
                parts[count] = trim(current);
            }
            count++;
            current = "";
        } else {
            current += line[i];
        }
    }
    if (count < maxParts) {
        parts[count] = trim(current);
    }
    count++;
    return count;
}

// "aHMED   raza" becomes "Ahmed Raza".
string properName(string name) {
    string result = "";
    bool newWord = true;
    for (int i = 0; i < (int)name.length(); i++) {
        char c = name[i];
        if (c == ' ') {
            if (!newWord) {
                result += ' ';
            }
            newWord = true;
            continue;
        }
        if (newWord && c >= 'a' && c <= 'z') {
            c = (char)(c - 32);
        } else if (!newWord && c >= 'A' && c <= 'Z') {
            c = (char)(c + 32);
        }
        result += c;
        newWord = false;
    }
    return trim(result);
}

// Puts text in the middle of a given width (used for receipts).
string centerInWidth(string text, int width) {
    int pad = (width - (int)text.length()) / 2;
    if (pad < 0) {
        pad = 0;
    }
    return string(pad, ' ') + text;
}


// ============================================================================
// SECTION 4 : DATE AND TIME HELPERS
// ----------------------------------------------------------------------------

// Dates are stored as "YYYY-MM-DD" (example 2026-12-08). In this format,
// a normal string comparison also tells which date comes first.
// Times are stored as "HH:MM" in 24 hour format.
// ============================================================================

// Reads today's date from the computer clock.
string getToday() {
    time_t now = time(0);
    tm local = *localtime(&now);   // the library's way to split time into day, month, year
    return intToStr(local.tm_year + 1900) + "-" + padNumber(local.tm_mon + 1, 2) +
           "-" + padNumber(local.tm_mday, 2);
}

// Reads the current time from the computer clock.
string getCurrentTime() {
    time_t now = time(0);
    tm local = *localtime(&now);
    return padNumber(local.tm_hour, 2) + ":" + padNumber(local.tm_min, 2);
}

// True for years with 366 days, for example 2028.
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Returns how many days a month has. February has 29 in a leap year.
int daysInMonth(int year, int month) {
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return DAYS[month - 1];
}

// These three take one part out of a date like "2026-12-08".
int getYear(string date)  { return strToInt(date.substr(0, 4)); }
int getMonth(string date) { return strToInt(date.substr(5, 2)); }
int getDay(string date)   { return strToInt(date.substr(8, 2)); }

// Joins year, month and day into a date like "2026-12-08".
string makeDate(int year, int month, int day) {
    return padNumber(year, 4) + "-" + padNumber(month, 2) + "-" + padNumber(day, 2);
}

// Checks a stored date like "2026-12-08".
bool isValidDate(string date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    if (!isAllDigits(date.substr(0, 4)) || !isAllDigits(date.substr(5, 2)) ||
        !isAllDigits(date.substr(8, 2))) {
        return false;
    }
    int year = getYear(date);
    int month = getMonth(date);
    int day = getDay(date);
    if (year < 2000 || year > 2100 || month < 1 || month > 12) {
        return false;
    }
    return day >= 1 && day <= daysInMonth(year, month);
}

// Adds a number of days to a date (moves day by day, month by month).
string addDays(string date, int days) {
    int year = getYear(date);
    int month = getMonth(date);
    int day = getDay(date);
    for (int i = 0; i < days; i++) {
        day++;
        if (day > daysInMonth(year, month)) {
            day = 1;
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }
    }
    return makeDate(year, month, day);
}

// Adds months to a date. 31-Jan plus 1 month becomes 28-Feb (or 29-Feb).
string addMonths(string date, int months) {
    int year = getYear(date);
    int month = getMonth(date) + months;
    int day = getDay(date);
    while (month > 12) {
        month = month - 12;
        year++;
    }
    if (day > daysInMonth(year, month)) {
        day = daysInMonth(year, month);
    }
    return makeDate(year, month, day);
}

// Counts days from 1-Jan-2000 up to the date. Used to find the gap between dates.
int dateToDayNumber(string date) {
    int year = getYear(date);
    int month = getMonth(date);
    int total = 0;
    for (int y = 2000; y < year; y++) {
        if (isLeapYear(y)) {
            total += 366;
        } else {
            total += 365;
        }
    }
    for (int m = 1; m < month; m++) {
        total += daysInMonth(year, m);
    }
    return total + getDay(date);
}

// Days from "fromDate" to "toDate" (negative if toDate is earlier).
int daysBetween(string fromDate, string toDate) {
    return dateToDayNumber(toDate) - dateToDayNumber(fromDate);
}

// "2026-12-08" becomes "08-Dec-2026" for display.
string prettyDate(string date) {
    if (!isValidDate(date)) {
        return date;
    }
    return padNumber(getDay(date), 2) + "-" + MONTH_NAMES[getMonth(date) - 1] + "-" +
           intToStr(getYear(date));
}

// Checks a stored time like "09:30" (24 hour format).
bool isValidTime(string timeText) {
    if (timeText.length() != 5 || timeText[2] != ':') {
        return false;
    }
    int hours = strToInt(timeText.substr(0, 2));
    int minutes = strToInt(timeText.substr(3, 2));
    return hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59;
}

// Changes a time to minutes after midnight, for example "01:30" becomes 90.
int timeToMinutes(string timeText) {
    return strToInt(timeText.substr(0, 2)) * 60 + strToInt(timeText.substr(3, 2));
}

// 95 minutes becomes "1h 35m".
string durationText(int minutes) {
    if (minutes < 0) {
        minutes = 0;
    }
    return intToStr(minutes / 60) + "h " + padNumber(minutes % 60, 2) + "m";
}


// ============================================================================
// SECTION 5 : SCREEN, COLOR AND MESSAGE HELPERS
// ============================================================================

// Changes the color of the text printed after this call.
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)color);
}

// Clears everything on the console screen.
void clearScreen() {
    system("cls");
}

// Prints one symbol across the whole screen width, like ======.
void printLine(char symbol) {
    cout << string(SCREEN_WIDTH, symbol) << endl;
}

// Prints text in the middle of the screen.
void printCentered(string text) {
    int pad = (SCREEN_WIDTH - (int)text.length()) / 2;
    if (pad < 0) {
        pad = 0;
    }
    cout << string(pad, ' ') << text << endl;
}

// Clears the screen and draws the gym banner with the page title.
void printHeader(string title) {
    clearScreen();
    setColor(COLOR_TITLE);
    printLine('=');
    printCentered("V Y T R O N    F I T N E S S");
    setColor(COLOR_DIM);
    printCentered("Gym Membership Manager");
    setColor(COLOR_TITLE);
    printLine('=');
    string dateText = "Today: " + prettyDate(getToday());
    setColor(COLOR_BRIGHT);
    cout << "  >> " << left << setw(SCREEN_WIDTH - 5 - (int)dateText.length()) << title;
    setColor(COLOR_DIM);
    cout << dateText << endl;
    setColor(COLOR_TITLE);
    printLine('-');
    setColor(COLOR_NORMAL);
    cout << endl;
}

// Prints a small colored heading inside a page.
void printSubTitle(string title) {
    setColor(COLOR_ACCENT);
    cout << "  " << title << endl;
    cout << "  " << string(title.length(), '~') << endl;
    setColor(COLOR_NORMAL);
}

// Prints one menu line, for example "[1] Dashboard".
void printMenuOption(int number, string text) {
    setColor(COLOR_ACCENT);
    cout << "    [" << number << "] ";
    setColor(COLOR_BRIGHT);
    cout << text << endl;
    setColor(COLOR_NORMAL);
}

// Prints "  Label            : value"
void printLabel(string label, string value) {
    setColor(COLOR_DIM);
    cout << "  " << left << setw(20) << label << ": ";
    setColor(COLOR_BRIGHT);
    cout << value << endl;
    setColor(COLOR_NORMAL);
}

// Prints a green message for something that worked.
void showSuccess(string message) {
    setColor(COLOR_SUCCESS);
    cout << "  [OK] " << message << endl;
    setColor(COLOR_NORMAL);
}

// Prints a red message for something that went wrong.
void showError(string message) {
    setColor(COLOR_ERROR);
    cout << "  [ERROR] " << message << endl;
    setColor(COLOR_NORMAL);
}

// Prints a yellow message for something to be careful about.
void showWarning(string message) {
    setColor(COLOR_WARNING);
    cout << "  [!] " << message << endl;
    setColor(COLOR_NORMAL);
}

// Prints a cyan message with extra information.
void showInfo(string message) {
    setColor(COLOR_TITLE);
    cout << "  [i] " << message << endl;
    setColor(COLOR_NORMAL);
}

// Gives each status word its own color.
int statusColor(string status) {
    if (status == "ACTIVE" || status == "PAID" || status == "INSIDE") {
        return COLOR_SUCCESS;
    }
    if (status == "UNPAID" || status == "EXPIRING") {
        return COLOR_WARNING;
    }
    return COLOR_ERROR;   // EXPIRED, BLOCKED, OVERDUE
}

// Prints a status word in its own color, using a fixed column width.
void printStatus(string status, int width) {
    setColor(statusColor(status));
    cout << left << setw(width) << status;
    setColor(COLOR_NORMAL);
}

// Prints the colored heading row of a table followed by a dashed line.
void printTableHeading(string headingText) {
    setColor(COLOR_TITLE);
    cout << headingText << endl;
    setColor(COLOR_DIM);
    printLine('-');
    setColor(COLOR_NORMAL);
}


// ============================================================================
// SECTION 6 : SAFE INPUT HELPERS
// ----------------------------------------------------------------------------

// All input is read as a full line with getline(). Numbers are checked
// before use, so typing letters where a number is expected never breaks cin.
// ============================================================================

// Shows a question and returns the line typed by the user, without extra spaces.
string readLine(string prompt) {
    string text;
    setColor(COLOR_BRIGHT);
    cout << "  " << prompt;
    setColor(COLOR_NORMAL);
    if (!getline(cin, text)) {
        // The input was closed (for example Ctrl+Z). All data is already
        // saved after every change, so it is safe to end the program.
        cout << endl;
        showWarning("Input closed. All data is saved. Closing the program.");
        exit(0);
    }
    return trim(text);
}

// Keeps asking until the user types a whole number between minValue and maxValue.
int readInt(string prompt, int minValue, int maxValue) {
    while (true) {
        string text = readLine(prompt);
        int value = strToInt(text);
        if (value != -1 && value >= minValue && value <= maxValue) {
            return value;
        }
        showError("Please enter a whole number from " + intToStr(minValue) + " to " +
                  intToStr(maxValue) + ".");
    }
}

// Reads a menu choice from 0 up to the last option.
int readMenuChoice(int lastOption) {
    cout << endl;
    return readInt("Enter your choice: ", 0, lastOption);
}

// Keeps asking until the user types Y or N.
bool confirmYesNo(string prompt) {
    while (true) {
        string answer = toLowerCase(readLine(prompt));
        if (answer == "y" || answer == "yes") {
            return true;
        }
        if (answer == "n" || answer == "no") {
            return false;
        }
        showError("Please type Y for yes or N for no.");
    }
}

// Waits for Enter so the user has time to read the screen.
void pauseScreen() {
    cout << endl;
    setColor(COLOR_DIM);
    cout << "  Press Enter to continue...";
    setColor(COLOR_NORMAL);
    string ignored;
    if (!getline(cin, ignored)) {
        cout << endl;
        exit(0);
    }
}

// Message shown whenever the user cancels something.
void showCancelled() {
    showWarning("Cancelled. Nothing was changed.");
    pauseScreen();
}

// Used by long lists: after every PAGE_SIZE rows it asks the user to continue.
// Returns false when the user wants to stop.
bool continueList(int rowsShown) {
    if (rowsShown > 0 && rowsShown % PAGE_SIZE == 0) {
        string answer = readLine("-- More rows. Press Enter to see more, or type 0 to stop: ");
        return answer != "0";
    }
    return true;
}

// Reads a date typed as DD-MM-YYYY. Empty input means today.
// Returns the date as YYYY-MM-DD, or "" if the user typed 0 to cancel.
string readDate(string prompt) {
    while (true) {
        string value = readLine(prompt);
        if (value == "0") {
            return "";
        }
        if (value == "") {
            return getToday();
        }
        if (value.length() == 10 && value[2] == '-' && value[5] == '-') {
            string converted = value.substr(6, 4) + "-" + value.substr(3, 2) + "-" +
                               value.substr(0, 2);
            if (isValidDate(converted)) {
                return converted;
            }
        }
        showError("Please type the date as DD-MM-YYYY, for example 05-12-2026.");
    }
}


// ############################################################################
// ############################################################################
//   PART 2 OF 5 : VALIDATION, SEARCHING AND FILE HANDLING
// ############################################################################
// ############################################################################

// ============================================================================
// SECTION 7 : VALIDATION HELPERS
// ============================================================================

// Letters, spaces and dots only, 3 to 30 characters.
bool isValidName(string name) {
    if (name.length() < 3 || name.length() > 30 || !isLetter(name[0])) {
        return false;
    }
    for (int i = 0; i < (int)name.length(); i++) {
        if (!isLetter(name[i]) && name[i] != ' ' && name[i] != '.') {
            return false;
        }
    }
    return true;
}

// Pakistani CNIC format: 12345-1234567-1
bool isValidCnic(string cnic) {
    if (cnic.length() != 15 || cnic[5] != '-' || cnic[13] != '-') {
        return false;
    }
    for (int i = 0; i < 15; i++) {
        if (i != 5 && i != 13 && !isDigit(cnic[i])) {
            return false;
        }
    }
    return true;
}

// Pakistani mobile number: 11 digits starting with 03
bool isValidPhone(string phone) {
    return phone.length() == 11 && isAllDigits(phone) && phone[0] == '0' && phone[1] == '3';
}

// Simple email check: one @, a dot after it, allowed characters only.
bool isValidEmail(string email) {
    if (email.length() < 6 || email.length() > 40) {
        return false;
    }
    int atPosition = -1;
    int atCount = 0;
    for (int i = 0; i < (int)email.length(); i++) {
        char c = email[i];
        if (c == '@') {
            atCount++;
            atPosition = i;
        } else if (!isLetter(c) && !isDigit(c) && c != '.' && c != '_' && c != '-') {
            return false;
        }
    }
    if (atCount != 1 || atPosition < 1) {
        return false;
    }
    string domain = email.substr(atPosition + 1);
    int dot = (int)domain.find('.');
    if (dot < 1 || domain[domain.length() - 1] == '.') {
        return false;
    }
    return email[0] != '.' && email[atPosition - 1] != '.';
}

// 6 to 20 characters, at least one letter and one digit, no spaces or '|'.
bool isValidPassword(string password) {
    if (password.length() < 6 || password.length() > 20) {
        return false;
    }
    bool hasLetter = false;
    bool hasDigit = false;
    for (int i = 0; i < (int)password.length(); i++) {
        if (password[i] == ' ' || password[i] == '|') {
            return false;
        }
        if (isLetter(password[i])) {
            hasLetter = true;
        }
        if (isDigit(password[i])) {
            hasDigit = true;
        }
    }
    return hasLetter && hasDigit;
}

// Admin usernames: 4 to 20 letters, digits or underscore.
bool isValidUsername(string username) {
    if (username.length() < 4 || username.length() > 20) {
        return false;
    }
    for (int i = 0; i < (int)username.length(); i++) {
        if (!isLetter(username[i]) && !isDigit(username[i]) && username[i] != '_') {
            return false;
        }
    }
    return true;
}

// Plan features cannot use the characters that separate data in files.
bool isValidFeature(string feature) {
    if (feature.length() < 3 || feature.length() > 50) {
        return false;
    }
    return feature.find('|') == string::npos && feature.find(';') == string::npos;
}


// ============================================================================
// SECTION 8 : SEARCH AND STATUS HELPERS
// ============================================================================

// Linear search: returns the array position of a member ID, or -1 if not found.
int findMemberIndex(int id) {
    for (int i = 0; i < memberCount; i++) {
        if (memId[i] == id) {
            return i;
        }
    }
    return -1;
}

// Returns the array position of a plan ID, or -1 if not found.
int findPlanIndex(int id) {
    for (int i = 0; i < planCount; i++) {
        if (planId[i] == id) {
            return i;
        }
    }
    return -1;
}

// Returns the array position of a bill number, or -1 if not found.
int findBillIndex(int number) {
    for (int i = 0; i < billCount; i++) {
        if (billNo[i] == number) {
            return i;
        }
    }
    return -1;
}

// Returns the array position of an admin username, or -1 if not found.
int findAdminIndex(string username) {
    for (int i = 0; i < adminCount; i++) {
        if (toLowerCase(adminUser[i]) == toLowerCase(username)) {
            return i;
        }
    }
    return -1;
}

// The "skipIndex" member is ignored. This is used while editing, so a member's
// own email does not count as a duplicate.
int findMemberByEmail(string email, int skipIndex) {
    for (int i = 0; i < memberCount; i++) {
        if (i != skipIndex && toLowerCase(memEmail[i]) == toLowerCase(email)) {
            return i;
        }
    }
    return -1;
}

// Same search by phone number.
int findMemberByPhone(string phone, int skipIndex) {
    for (int i = 0; i < memberCount; i++) {
        if (i != skipIndex && memPhone[i] == phone) {
            return i;
        }
    }
    return -1;
}

// Same search by CNIC.
int findMemberByCnic(string cnic, int skipIndex) {
    for (int i = 0; i < memberCount; i++) {
        if (i != skipIndex && memCnic[i] == cnic) {
            return i;
        }
    }
    return -1;
}

// Returns the name of a plan from its ID.
string getPlanName(int id) {
    int index = findPlanIndex(id);
    if (index == -1) {
        return "Unknown";
    }
    return planName[index];
}

// Returns the name of a member from their ID.
string getMemberName(int id) {
    int index = findMemberIndex(id);
    if (index == -1) {
        return "(removed)";
    }
    return memName[index];
}

// Returns the next free member ID: the highest used ID plus 1.
int nextMemberId() {
    int highest = FIRST_MEMBER_ID - 1;
    for (int i = 0; i < memberCount; i++) {
        if (memId[i] > highest) {
            highest = memId[i];
        }
    }
    return highest + 1;
}

// Returns the next free bill number.
int nextBillNo() {
    int highest = FIRST_BILL_NO - 1;
    for (int i = 0; i < billCount; i++) {
        if (billNo[i] > highest) {
            highest = billNo[i];
        }
    }
    return highest + 1;
}

// Returns the next free visit number.
int nextAttendanceNo() {
    int highest = 0;
    for (int i = 0; i < attCount; i++) {
        if (attNo[i] > highest) {
            highest = attNo[i];
        }
    }
    return highest + 1;
}

// Returns the next free plan ID.
int nextPlanId() {
    int highest = 0;
    for (int i = 0; i < planCount; i++) {
        if (planId[i] > highest) {
            highest = planId[i];
        }
    }
    return highest + 1;
}

// A bill is overdue when it is unpaid and its due date has passed.
bool isBillOverdue(int billIndex) {
    return billStatus[billIndex] == "UNPAID" && billDue[billIndex] < getToday();
}

// PAID, UNPAID or OVERDUE
string getBillStatusText(int billIndex) {
    if (billStatus[billIndex] == "PAID") {
        return "PAID";
    }
    if (isBillOverdue(billIndex)) {
        return "OVERDUE";
    }
    return "UNPAID";
}

// Returns the index of the member's first unpaid bill, or -1.
int findUnpaidBill(int memberIdValue) {
    for (int i = 0; i < billCount; i++) {
        if (billMember[i] == memberIdValue && billStatus[i] == "UNPAID") {
            return i;
        }
    }
    return -1;
}

// Returns the index of the member's first overdue bill, or -1.
int findOverdueBill(int memberIdValue) {
    for (int i = 0; i < billCount; i++) {
        if (billMember[i] == memberIdValue && isBillOverdue(i)) {
            return i;
        }
    }
    return -1;
}

// BLOCKED (overdue bill), EXPIRED (membership ended) or ACTIVE
string getMemberStatus(int memberIndex) {
    if (findOverdueBill(memId[memberIndex]) != -1) {
        return "BLOCKED";
    }
    if (memExpiry[memberIndex] < getToday()) {
        return "EXPIRED";
    }
    return "ACTIVE";
}

// Returns the index of the member's open visit (checked in, not yet out), or -1.
int findOpenVisit(int memberIdValue) {
    for (int i = 0; i < attCount; i++) {
        if (attMember[i] == memberIdValue && attOut[i] == "-") {
            return i;
        }
    }
    return -1;
}

// Text like "25 days left", "Due today" or "Ended 4 days ago".
string daysLeftText(string expiryDate) {
    int days = daysBetween(getToday(), expiryDate);
    if (days > 1) {
        return intToStr(days) + " days left";
    }
    if (days == 1) {
        return "1 day left";
    }
    if (days == 0) {
        return "Due today";
    }
    if (days == -1) {
        return "Ended 1 day ago";
    }
    return "Ended " + intToStr(-days) + " days ago";
}


// ============================================================================
// SECTION 9 : FILE HANDLING (LOAD AND SAVE)
// ----------------------------------------------------------------------------

// Every file stores one record per line, written as a neat table with setw():
//
//   # ID   | Name                   | Gender  | ...
//   #------+------------------------+---------+ ...
//   1001   | Ahmed Raza             | Male    | ...
//
// Columns are separated by '|'. When loading, the extra spaces are removed
// with trim(). Lines starting with '#' (titles and dashed lines) are skipped.
// Data is saved right after every change, so nothing is lost if the
// program is closed suddenly.
// ============================================================================

// Column widths of each data file (used with setw when saving).
// Each width is at least the longest value the program accepts for that column
// (name 30, email 40, password 20, username 20), so the columns always line up.
const int ADMIN_WIDTHS[3]       = {20, 20, 30};
const int PLAN_WIDTHS[4]        = {6, 12, 13, 40};
const int MEMBER_WIDTHS[12]     = {6, 30, 7, 15, 11, 40, 20, 7, 6, 10, 10, 10};
const int BILL_WIDTHS[13]       = {7, 7, 5, 6, 8, 8, 8, 8, 10, 10, 6, 10, 6};
const int ATTENDANCE_WIDTHS[5]  = {7, 7, 10, 8, 9};
const int SETTING_WIDTHS[2]     = {9, 5};

// Builds the dashed line written under the column titles, for example
// "#------+--------+-----". Each '-+-' sits exactly under a ' | '.
string dashLine(const int widths[], int columns) {
    string line = "#" + string(widths[0] - 1, '-');
    for (int i = 1; i < columns; i++) {
        line += "-+-" + string(widths[i], '-');
    }
    return line;
}

// True if a line of a file holds a record. Empty lines, column titles and
// dashed lines (they start with '#') are not records.
bool isDataLine(string line) {
    line = trim(line);
    return line != "" && line[0] != '#';
}

// Tells the user how many lines of a file could not be read.
void reportBadLines(string fileName, int badLines) {
    if (badLines > 0) {
        showWarning(intToStr(badLines) + " damaged or extra line(s) in " + fileName +
                    " were skipped.");
        loadProblems += badLines;
    }
}

// Creates the data and receipts folders if they do not exist yet.
void createDataFolders() {
    CreateDirectoryA(DATA_FOLDER.c_str(), NULL);      // does nothing if it already exists
    CreateDirectoryA(RECEIPT_FOLDER.c_str(), NULL);
}

// ----- Settings -----

// Writes the late fee to settings.txt. Returns false if the file cannot be opened.
bool saveSettings() {
    ofstream file(SETTINGS_FILE.c_str());
    if (!file) {
        showError("Could not save " + SETTINGS_FILE + ".");
        return false;
    }
    file << left << setw(SETTING_WIDTHS[0]) << "# Setting" << " | " << "Value" << endl;
    file << dashLine(SETTING_WIDTHS, 2) << endl;
    file << left << setw(SETTING_WIDTHS[0]) << "lateFee" << " | " << lateFeeAmount << endl;
    file.close();
    return true;
}

// Reads the late fee from settings.txt.
void loadSettings() {
    ifstream file(SETTINGS_FILE.c_str());
    if (!file) {
        lateFeeAmount = DEFAULT_LATE_FEE;
        saveSettings();
        return;
    }
    string line;
    string parts[MAX_FIELDS];
    while (getline(file, line)) {
        if (!isDataLine(line)) {
            continue;
        }
        int count = splitLine(line, '|', parts, MAX_FIELDS);
        if (count == 2 && parts[0] == "lateFee" && strToInt(parts[1]) >= 0) {
            lateFeeAmount = strToInt(parts[1]);
        }
    }
    file.close();
}

// ----- Admins -----

// Writes all admin accounts to admins.txt.
bool saveAdmins() {
    ofstream file(ADMINS_FILE.c_str());
    if (!file) {
        showError("Could not save " + ADMINS_FILE + ".");
        return false;
    }
    file << left << setw(ADMIN_WIDTHS[0]) << "# Username" << " | " << setw(ADMIN_WIDTHS[1])
         << "Password" << " | " << "Full Name" << endl;
    file << dashLine(ADMIN_WIDTHS, 3) << endl;
    for (int i = 0; i < adminCount; i++) {
        file << left << setw(ADMIN_WIDTHS[0]) << adminUser[i] << " | " << setw(ADMIN_WIDTHS[1])
             << adminPass[i] << " | " << adminName[i] << endl;
    }
    file.close();
    return true;
}

// Creates the first admin account when none exists, or nobody could log in.
void addDefaultAdmin() {
    adminUser[0] = "admin";
    adminPass[0] = "admin123";
    adminName[0] = "Head Admin";
    adminCount = 1;
    saveAdmins();
    showInfo("No admin accounts found. Default admin created (admin / admin123).");
}

// Reads admins.txt into the admin arrays.
void loadAdmins() {
    adminCount = 0;
    ifstream file(ADMINS_FILE.c_str());
    if (file) {
        string line;
        string parts[MAX_FIELDS];
        int badLines = 0;
        while (getline(file, line)) {
            if (!isDataLine(line)) {
                continue;
            }
            int count = splitLine(line, '|', parts, MAX_FIELDS);
            if (count != 3 || adminCount >= MAX_ADMINS || parts[0] == "" || parts[1] == "" ||
                findAdminIndex(parts[0]) != -1) {
                badLines++;
                continue;
            }
            adminUser[adminCount] = parts[0];
            adminPass[adminCount] = parts[1];
            adminName[adminCount] = parts[2];
            adminCount++;
        }
        file.close();
        reportBadLines("admins.txt", badLines);
    }
    if (adminCount == 0) {
        addDefaultAdmin();
    }
}

// ----- Plans -----

// Writes all plans to plans.txt.
bool savePlans() {
    ofstream file(PLANS_FILE.c_str());
    if (!file) {
        showError("Could not save " + PLANS_FILE + ".");
        return false;
    }
    file << left << setw(PLAN_WIDTHS[0]) << "# ID" << " | " << setw(PLAN_WIDTHS[1]) << "Name"
         << " | " << setw(PLAN_WIDTHS[2]) << "Monthly Price" << " | "
         << "Features (separated by ;)" << endl;
    file << dashLine(PLAN_WIDTHS, 4) << endl;
    for (int i = 0; i < planCount; i++) {
        file << left << setw(PLAN_WIDTHS[0]) << planId[i] << " | " << setw(PLAN_WIDTHS[1])
             << planName[i] << " | " << setw(PLAN_WIDTHS[2]) << planPrice[i] << " | "
             << planFeatures[i] << endl;
    }
    file.close();
    return true;
}

// Adds one plan to the plan arrays.
void addDefaultPlan(string name, int price, string features) {
    planId[planCount] = planCount + 1;
    planName[planCount] = name;
    planPrice[planCount] = price;
    planFeatures[planCount] = features;
    planCount++;
}

// Creates the four standard plans. Used when the plans file is missing or empty.
void addDefaultPlans() {
    addDefaultPlan("Basic", 3000,
                   "Gym floor and weights area;Locker room and showers;Free fitness assessment");
    addDefaultPlan("Standard", 5000,
                   "Everything in Basic;Cardio zone;Personal locker;2 group classes per week");
    addDefaultPlan("Premium", 8000,
                   "Everything in Standard;Personal trainer 2 days per week;"
                   "Steam and sauna;Unlimited group classes");
    addDefaultPlan("VIP", 12000,
                   "Everything in Premium;Personal trainer every day;"
                   "Monthly diet plan by nutritionist;Free protein shake after workout;"
                   "Reserved parking");
}

// Checks one line of plans.txt (already split into parts).
// Returns true if it can be stored safely.
bool isValidPlanLine(string parts[], int count) {
    if (count != 4 || planCount >= MAX_PLANS) {
        return false;
    }
    int id = strToInt(parts[0]);
    int price = strToInt(parts[2]);
    if (id <= 0 || price <= 0) {
        return false;
    }
    return findPlanIndex(id) == -1;   // the same plan must not be loaded twice
}

// Reads plans.txt into the plan arrays.
void loadPlans() {
    planCount = 0;
    ifstream file(PLANS_FILE.c_str());
    if (file) {
        string line;
        string parts[MAX_FIELDS];
        int badLines = 0;
        while (getline(file, line)) {
            if (!isDataLine(line)) {
                continue;
            }
            int count = splitLine(line, '|', parts, MAX_FIELDS);
            if (!isValidPlanLine(parts, count)) {
                badLines++;
                continue;
            }
            planId[planCount] = strToInt(parts[0]);
            planName[planCount] = parts[1];
            planPrice[planCount] = strToInt(parts[2]);
            planFeatures[planCount] = parts[3];
            planCount++;
        }
        file.close();
        reportBadLines("plans.txt", badLines);
    }
    if (planCount == 0) {
        addDefaultPlans();
        savePlans();
    }
}

// ----- Members -----

// Writes all members to members.txt, one member per line.
bool saveMembers() {
    ofstream file(MEMBERS_FILE.c_str());
    if (!file) {
        showError("Could not save " + MEMBERS_FILE + ".");
        return false;
    }
    const string titles[12] = {"# ID", "Name", "Gender", "CNIC", "Phone", "Email", "Password",
                               "Plan ID", "Months", "Start Date", "Due Date", "Join Date"};
    file << left;
    for (int c = 0; c < 11; c++) {
        file << setw(MEMBER_WIDTHS[c]) << titles[c] << " | ";
    }
    file << titles[11] << endl;
    file << dashLine(MEMBER_WIDTHS, 12) << endl;
    for (int i = 0; i < memberCount; i++) {
        file << left << setw(MEMBER_WIDTHS[0]) << memId[i] << " | "
             << setw(MEMBER_WIDTHS[1]) << memName[i] << " | "
             << setw(MEMBER_WIDTHS[2]) << memGender[i] << " | "
             << setw(MEMBER_WIDTHS[3]) << memCnic[i] << " | "
             << setw(MEMBER_WIDTHS[4]) << memPhone[i] << " | "
             << setw(MEMBER_WIDTHS[5]) << memEmail[i] << " | "
             << setw(MEMBER_WIDTHS[6]) << memPass[i] << " | "
             << setw(MEMBER_WIDTHS[7]) << memPlan[i] << " | "
             << setw(MEMBER_WIDTHS[8]) << memMonths[i] << " | "
             << setw(MEMBER_WIDTHS[9]) << memStart[i] << " | "
             << setw(MEMBER_WIDTHS[10]) << memExpiry[i] << " | "
             << memJoin[i] << endl;
    }
    file.close();
    return true;
}

// Checks one line of members.txt (already split into parts).
// Returns true if every field is correct and nothing is repeated.
bool isValidMemberLine(string parts[], int count) {
    if (count != 12 || memberCount >= MAX_MEMBERS) {
        return false;
    }
    // Numbers: member ID, plan ID and months must be more than zero
    if (strToInt(parts[0]) <= 0 || strToInt(parts[7]) <= 0 || strToInt(parts[8]) <= 0) {
        return false;
    }
    // Text fields must have the right format
    if (!isValidCnic(parts[3]) || !isValidPhone(parts[4]) || !isValidEmail(parts[5])) {
        return false;
    }
    if (parts[6] == "") {
        return false;
    }
    // Start date, due date and joining date must be real dates
    if (!isValidDate(parts[9]) || !isValidDate(parts[10]) || !isValidDate(parts[11])) {
        return false;
    }
    // ID, email, phone and CNIC must not belong to a member loaded earlier
    if (findMemberIndex(strToInt(parts[0])) != -1 || findMemberByEmail(parts[5], -1) != -1) {
        return false;
    }
    if (findMemberByPhone(parts[4], -1) != -1 || findMemberByCnic(parts[3], -1) != -1) {
        return false;
    }
    return true;
}

// Copies one checked line of members.txt into the member arrays.
void storeMemberLine(string parts[]) {
    memId[memberCount] = strToInt(parts[0]);
    memName[memberCount] = parts[1];
    memGender[memberCount] = parts[2];
    memCnic[memberCount] = parts[3];
    memPhone[memberCount] = parts[4];
    memEmail[memberCount] = toLowerCase(parts[5]);
    memPass[memberCount] = parts[6];
    memPlan[memberCount] = strToInt(parts[7]);
    memMonths[memberCount] = strToInt(parts[8]);
    memStart[memberCount] = parts[9];
    memExpiry[memberCount] = parts[10];
    memJoin[memberCount] = parts[11];
    memberCount++;
}

// Reads members.txt line by line into the member arrays.
void loadMembers() {
    memberCount = 0;
    ifstream file(MEMBERS_FILE.c_str());
    if (!file) {
        return;   // no members yet
    }
    string line;
    string parts[MAX_FIELDS];
    int badLines = 0;
    while (getline(file, line)) {
        if (!isDataLine(line)) {
            continue;
        }
        int count = splitLine(line, '|', parts, MAX_FIELDS);
        if (isValidMemberLine(parts, count)) {
            storeMemberLine(parts);
        } else {
            badLines++;
        }
    }
    file.close();
    reportBadLines("members.txt", badLines);
}

// ----- Bills -----

// Writes all bills to bills.txt, one bill per line.
bool saveBills() {
    ofstream file(BILLS_FILE.c_str());
    if (!file) {
        showError("Could not save " + BILLS_FILE + ".");
        return false;
    }
    const string titles[13] = {"# Bill", "Member", "Plan", "Months", "Amount", "Discount",
                               "Late Fee", "Total", "Issue Date", "Due Date", "Status",
                               "Paid Date", "Method"};
    file << left;
    for (int c = 0; c < 12; c++) {
        file << setw(BILL_WIDTHS[c]) << titles[c] << " | ";
    }
    file << titles[12] << endl;
    file << dashLine(BILL_WIDTHS, 13) << endl;
    for (int i = 0; i < billCount; i++) {
        // Money columns (amount, discount, late fee, total) are right aligned.
        file << left << setw(BILL_WIDTHS[0]) << billNo[i] << " | "
             << setw(BILL_WIDTHS[1]) << billMember[i] << " | "
             << setw(BILL_WIDTHS[2]) << billPlan[i] << " | "
             << setw(BILL_WIDTHS[3]) << billMonths[i] << " | "
             << right << setw(BILL_WIDTHS[4]) << billAmount[i] << " | "
             << setw(BILL_WIDTHS[5]) << billDiscount[i] << " | "
             << setw(BILL_WIDTHS[6]) << billLate[i] << " | "
             << setw(BILL_WIDTHS[7]) << billTotal[i] << " | "
             << left << setw(BILL_WIDTHS[8]) << billIssue[i] << " | "
             << setw(BILL_WIDTHS[9]) << billDue[i] << " | "
             << setw(BILL_WIDTHS[10]) << billStatus[i] << " | "
             << setw(BILL_WIDTHS[11]) << billPaidOn[i] << " | "
             << billMethod[i] << endl;
    }
    file.close();
    return true;
}

// Checks one line of bills.txt (already split into parts).
// Returns true if every field is correct.
bool isValidBillLine(string parts[], int count) {
    if (count != 13 || billCount >= MAX_BILLS) {
        return false;
    }
    // Bill number, member ID, plan ID and months must be more than zero
    for (int i = 0; i <= 3; i++) {
        if (strToInt(parts[i]) <= 0) {
            return false;
        }
    }
    // Amount, discount, late fee and total may be zero but not wrong
    for (int i = 4; i <= 7; i++) {
        if (strToInt(parts[i]) < 0) {
            return false;
        }
    }
    if (!isValidDate(parts[8]) || !isValidDate(parts[9])) {
        return false;
    }
    if (parts[10] != "PAID" && parts[10] != "UNPAID") {
        return false;
    }
    return findBillIndex(strToInt(parts[0])) == -1;   // bill number must be new
}

// Copies one checked line of bills.txt into the bill arrays.
void storeBillLine(string parts[]) {
    billNo[billCount] = strToInt(parts[0]);
    billMember[billCount] = strToInt(parts[1]);
    billPlan[billCount] = strToInt(parts[2]);
    billMonths[billCount] = strToInt(parts[3]);
    billAmount[billCount] = strToInt(parts[4]);
    billDiscount[billCount] = strToInt(parts[5]);
    billLate[billCount] = strToInt(parts[6]);
    billTotal[billCount] = strToInt(parts[7]);
    billIssue[billCount] = parts[8];
    billDue[billCount] = parts[9];
    billStatus[billCount] = parts[10];
    billPaidOn[billCount] = parts[11];
    billMethod[billCount] = parts[12];
    billCount++;
}

// Reads bills.txt line by line into the bill arrays.
void loadBills() {
    billCount = 0;
    ifstream file(BILLS_FILE.c_str());
    if (!file) {
        return;   // no bills yet
    }
    string line;
    string parts[MAX_FIELDS];
    int badLines = 0;
    while (getline(file, line)) {
        if (!isDataLine(line)) {
            continue;
        }
        int count = splitLine(line, '|', parts, MAX_FIELDS);
        if (isValidBillLine(parts, count)) {
            storeBillLine(parts);
        } else {
            badLines++;
        }
    }
    file.close();
    reportBadLines("bills.txt", badLines);
}

// ----- Attendance -----

// Writes all gym visits to attendance.txt, one visit per line.
bool saveAttendance() {
    ofstream file(ATTENDANCE_FILE.c_str());
    if (!file) {
        showError("Could not save " + ATTENDANCE_FILE + ".");
        return false;
    }
    file << left << setw(ATTENDANCE_WIDTHS[0]) << "# No." << " | " << setw(ATTENDANCE_WIDTHS[1])
         << "Member" << " | " << setw(ATTENDANCE_WIDTHS[2]) << "Date" << " | "
         << setw(ATTENDANCE_WIDTHS[3]) << "Check In" << " | " << "Check Out" << endl;
    file << dashLine(ATTENDANCE_WIDTHS, 5) << endl;
    for (int i = 0; i < attCount; i++) {
        file << left << setw(ATTENDANCE_WIDTHS[0]) << attNo[i] << " | "
             << setw(ATTENDANCE_WIDTHS[1]) << attMember[i] << " | "
             << setw(ATTENDANCE_WIDTHS[2]) << attDate[i] << " | "
             << setw(ATTENDANCE_WIDTHS[3]) << attIn[i] << " | " << attOut[i] << endl;
    }
    file.close();
    return true;
}

// Checks one line of attendance.txt (already split into parts).
// The check-out time may be "-" when the member has not left yet.
bool isValidVisitLine(string parts[], int count) {
    if (count != 5 || attCount >= MAX_ATTENDANCE) {
        return false;
    }
    if (strToInt(parts[0]) <= 0 || strToInt(parts[1]) <= 0) {
        return false;
    }
    if (!isValidDate(parts[2]) || !isValidTime(parts[3])) {
        return false;
    }
    return parts[4] == "-" || isValidTime(parts[4]);
}

// Reads attendance.txt line by line into the attendance arrays.
void loadAttendance() {
    attCount = 0;
    ifstream file(ATTENDANCE_FILE.c_str());
    if (!file) {
        return;   // no visits yet
    }
    string line;
    string parts[MAX_FIELDS];
    int badLines = 0;
    while (getline(file, line)) {
        if (!isDataLine(line)) {
            continue;
        }
        int count = splitLine(line, '|', parts, MAX_FIELDS);
        if (!isValidVisitLine(parts, count)) {
            badLines++;
            continue;
        }
        attNo[attCount] = strToInt(parts[0]);
        attMember[attCount] = strToInt(parts[1]);
        attDate[attCount] = parts[2];
        attIn[attCount] = parts[3];
        attOut[attCount] = parts[4];
        attCount++;
    }
    file.close();
    reportBadLines("attendance.txt", badLines);
}

// Loads every file. Called once when the program starts.
void loadAllData() {
    createDataFolders();
    loadSettings();
    loadAdmins();
    loadPlans();
    loadMembers();
    loadBills();
    loadAttendance();
}

// Adds the late fee (once) to every unpaid bill whose due date has passed.
void applyLateFees() {
    bool changed = false;
    for (int i = 0; i < billCount; i++) {
        if (isBillOverdue(i) && billLate[i] == 0 && lateFeeAmount > 0) {
            billLate[i] = lateFeeAmount;
            billTotal[i] = billAmount[i] - billDiscount[i] + billLate[i];
            changed = true;
        }
    }
    if (changed) {
        saveBills();
    }
}

// If someone forgot to check out on an earlier day, close that visit at 23:59.
void closeOldVisits() {
    bool changed = false;
    string today = getToday();
    for (int i = 0; i < attCount; i++) {
        if (attOut[i] == "-" && attDate[i] < today) {
            attOut[i] = "23:59";
            changed = true;
        }
    }
    if (changed) {
        saveAttendance();
    }
}


// ############################################################################
// ############################################################################
//   PART 3 OF 5 : PLANS, BILLING AND RENEWAL
// ############################################################################
// ############################################################################

// ============================================================================
// SECTION 10 : MEMBERSHIP PLANS
// ============================================================================

// Prints every feature of a plan on its own line.
void printPlanFeatures(int planIndex, string indent) {
    string features[MAX_FEATURES];
    int count = splitLine(planFeatures[planIndex], ';', features, MAX_FEATURES);
    if (count > MAX_FEATURES) {
        count = MAX_FEATURES;
    }
    for (int i = 0; i < count; i++) {
        if (features[i] != "") {
            setColor(COLOR_SUCCESS);
            cout << indent << "+ ";
            setColor(COLOR_NORMAL);
            cout << features[i] << endl;
        }
    }
}

// Price before discount: monthly price x number of months.
int durationAmount(int planIndex, int durationIndex) {
    return planPrice[planIndex] * DURATION_MONTHS[durationIndex];
}

// Discount in rupees for a plan and duration.
int durationDiscount(int planIndex, int durationIndex) {
    return durationAmount(planIndex, durationIndex) * DURATION_DISCOUNT[durationIndex] / 100;
}

// Final price the member pays: amount minus discount.
int durationPrice(int planIndex, int durationIndex) {
    return durationAmount(planIndex, durationIndex) - durationDiscount(planIndex, durationIndex);
}

// Table of all plans with prices for every duration.
void showPlansTable(int markPlanId) {
    cout << "  " << left << setw(5) << "No." << setw(14) << "Plan" << right << setw(15)
         << "1 Month" << setw(15) << "3 Months" << setw(15) << "6 Months" << setw(15)
         << "12 Months" << endl;
    setColor(COLOR_DIM);
    printLine('-');
    setColor(COLOR_NORMAL);
    for (int i = 0; i < planCount; i++) {
        string name = planName[i];
        if (planId[i] == markPlanId) {
            name = name + " *";
            setColor(COLOR_WARNING);
        }
        cout << "  " << left << setw(5) << intToStr(i + 1) + "." << setw(14) << fitText(name, 14)
             << right;
        for (int durationIndex = 0; durationIndex < DURATION_COUNT; durationIndex++) {
            cout << setw(15) << formatMoney(durationPrice(i, durationIndex));
        }
        cout << endl;
        setColor(COLOR_NORMAL);
    }
    setColor(COLOR_DIM);
    cout << "  Prices shown include the discount: 3 months 5%, 6 months 10%, 12 months 15%."
         << endl;
    if (markPlanId > 0) {
        cout << "  * = current plan" << endl;
    }
    setColor(COLOR_NORMAL);
    cout << left;
}

// Every plan with the full list of what is included.
void showPlansDetailed() {
    printHeader("Membership Plans");
    for (int i = 0; i < planCount; i++) {
        setColor(COLOR_WARNING);
        cout << "  [" << (i + 1) << "] " << toUpperCase(planName[i]);
        setColor(COLOR_BRIGHT);
        cout << "   " << formatMoney(planPrice[i]) << " per month" << endl;
        setColor(COLOR_NORMAL);
        printPlanFeatures(i, "       ");
        cout << endl;
    }
    printSubTitle("Prices by duration (after discount)");
    showPlansTable(-1);
}

// Lets the user pick a plan. Returns the plan index, or -1 if cancelled.
int choosePlan(int currentPlanId) {
    printSubTitle("Choose a plan");
    showPlansTable(currentPlanId);
    cout << endl;
    int choice = readInt("Plan number (0 to cancel): ", 0, planCount);
    return choice - 1;
}

// Lets the user pick 1, 3, 6 or 12 months. Returns the duration index, or -1.
int chooseDuration(int planIndex) {
    cout << endl;
    printSubTitle("Choose a duration for " + planName[planIndex]);
    printTableHeading("  No.  Duration           Amount       Discount       You Pay");
    for (int durationIndex = 0; durationIndex < DURATION_COUNT; durationIndex++) {
        cout << "  " << left << setw(5) << intToStr(durationIndex + 1) + "." << setw(12)
             << monthsText(DURATION_MONTHS[durationIndex])
             << right << setw(13) << formatMoney(durationAmount(planIndex, durationIndex)) << setw(15)
             << intToStr(DURATION_DISCOUNT[durationIndex]) + "%" << setw(14)
             << formatMoney(durationPrice(planIndex, durationIndex)) << endl;
    }
    cout << left << endl;
    int choice = readInt("Duration number (0 to cancel): ", 0, DURATION_COUNT);
    return choice - 1;
}

// Asks for a monthly price. Returns 0 if the admin cancelled or typed a price
// that is too low (the message is already shown here).
int readPlanPrice(string prompt) {
    int price = readInt(prompt, 0, 100000);
    if (price == 0) {
        showCancelled();
        return 0;
    }
    if (price < 500) {
        showError("The price must be at least Rs. 500.");
        pauseScreen();
        return 0;
    }
    return price;
}

// Admin option: changes the monthly price of a plan. Old bills are not touched.
void changePlanPrice() {
    printHeader("Change Plan Price");
    int planIndex = choosePlan(-1);
    if (planIndex < 0) {
        showCancelled();
        return;
    }
    cout << endl;
    printLabel("Plan", planName[planIndex]);
    printLabel("Current price", formatMoney(planPrice[planIndex]) + " per month");
    int newPrice = readPlanPrice("New monthly price (500 to 100000, 0 to cancel): ");
    if (newPrice == 0) {
        return;
    }
    if (!confirmYesNo("Change " + planName[planIndex] + " to " + formatMoney(newPrice) +
                      "? (Y/N): ")) {
        showCancelled();
        return;
    }
    planPrice[planIndex] = newPrice;
    if (savePlans()) {
        showSuccess("Price updated. New bills will use the new price. Old bills stay the same.");
    }
    pauseScreen();
}

// Asks for features one by one. Returns them joined with ';' or "" if cancelled.
string readFeatureList() {
    string joined = "";
    int count = 0;
    showInfo("Type one feature per line (3 to 50 characters). Press Enter on an empty line");
    showInfo("when you are done. Type 0 to cancel.");
    while (count < MAX_FEATURES) {
        string feature = readLine("Feature " + intToStr(count + 1) + ": ");
        if (feature == "0") {
            return "";
        }
        if (feature == "") {
            if (count == 0) {
                showError("A plan needs at least one feature.");
                continue;
            }
            break;
        }
        if (!isValidFeature(feature)) {
            showError("Feature must be 3 to 50 characters and cannot contain | or ;");
            continue;
        }
        if (count > 0) {
            joined += ";";
        }
        joined += feature;
        count++;
    }
    return joined;
}

// Admin option: replaces the list of features of a plan.
void editPlanFeatures() {
    printHeader("Edit Plan Features");
    int planIndex = choosePlan(-1);
    if (planIndex < 0) {
        showCancelled();
        return;
    }
    cout << endl;
    printSubTitle("Current features of " + planName[planIndex]);
    printPlanFeatures(planIndex, "    ");
    cout << endl;
    string features = readFeatureList();
    if (features == "") {
        showCancelled();
        return;
    }
    if (!confirmYesNo("Replace the features of " + planName[planIndex] + "? (Y/N): ")) {
        showCancelled();
        return;
    }
    planFeatures[planIndex] = features;
    if (savePlans()) {
        showSuccess("Features of " + planName[planIndex] + " updated.");
    }
    pauseScreen();
}

// Plan names: 3 to 12 letters or spaces.
bool isValidPlanName(string name) {
    if (name.length() < 3 || name.length() > 12) {
        return false;
    }
    for (int i = 0; i < (int)name.length(); i++) {
        if (!isLetter(name[i]) && name[i] != ' ') {
            return false;
        }
    }
    return true;
}

// Returns true if a plan with this name already exists.
bool isPlanNameTaken(string name) {
    for (int i = 0; i < planCount; i++) {
        if (toLowerCase(planName[i]) == toLowerCase(name)) {
            return true;
        }
    }
    return false;
}

// Keeps asking until a correct and unused plan name is typed. Returns "0" to cancel.
string readNewPlanName() {
    while (true) {
        string name = readLine("Plan name (3 to 12 letters): ");
        if (name == "0") {
            return "0";
        }
        if (!isValidPlanName(name)) {
            showError("Use 3 to 12 letters only.");
        } else if (isPlanNameTaken(properName(name))) {
            showError("A plan with this name already exists.");
        } else {
            return properName(name);
        }
    }
}

// Admin option: adds a new plan at the end of the plan arrays.
void addNewPlan() {
    printHeader("Add New Plan");
    if (planCount >= MAX_PLANS) {
        showError("You can have at most " + intToStr(MAX_PLANS) + " plans.");
        pauseScreen();
        return;
    }
    showInfo("Type 0 at any step to cancel.");
    string name = readNewPlanName();
    if (name == "0") {
        showCancelled();
        return;
    }
    int price = readPlanPrice("Monthly price (500 to 100000, 0 to cancel): ");
    if (price == 0) {
        return;
    }
    string features = readFeatureList();
    if (features == "") {
        showCancelled();
        return;
    }
    planId[planCount] = nextPlanId();
    planName[planCount] = name;
    planPrice[planCount] = price;
    planFeatures[planCount] = features;
    planCount++;
    if (savePlans()) {
        showSuccess("Plan " + name + " added at " + formatMoney(price) + " per month.");
    }
    pauseScreen();
}


// ============================================================================
// SECTION 11 : BILLING
// ============================================================================

// Creates a new unpaid bill. Returns its index, or -1 if there is no space.
int createBill(int memberIdValue, int planIndex, int durationIndex) {
    if (billCount >= MAX_BILLS) {
        showError("Bill storage is full. Cannot create more bills.");
        return -1;
    }
    int billIndex = billCount;
    billNo[billIndex] = nextBillNo();
    billMember[billIndex] = memberIdValue;
    billPlan[billIndex] = planId[planIndex];
    billMonths[billIndex] = DURATION_MONTHS[durationIndex];
    billAmount[billIndex] = durationAmount(planIndex, durationIndex);
    billDiscount[billIndex] = durationDiscount(planIndex, durationIndex);
    billLate[billIndex] = 0;
    billTotal[billIndex] = billAmount[billIndex] - billDiscount[billIndex];
    billIssue[billIndex] = getToday();
    billDue[billIndex] = addDays(getToday(), GRACE_DAYS);
    billStatus[billIndex] = "UNPAID";
    billPaidOn[billIndex] = "-";
    billMethod[billIndex] = "-";
    billCount++;
    return billIndex;
}

// One row of a receipt: " Label           : value"
string receiptRow(string label, string value) {
    string row = "  " + label;
    while (row.length() < 20) {
        row += " ";
    }
    return row + ": " + value;
}

// Builds all lines of a bill receipt into the "lines" array.
// The same lines are shown on screen and saved to a text file.
int buildReceipt(int billIndex, string lines[]) {
    int lineCount = 0;
    int discountPercent = 0;
    if (billAmount[billIndex] > 0) {
        discountPercent = billDiscount[billIndex] * 100 / billAmount[billIndex];
    }
    int monthlyFee = billAmount[billIndex] / billMonths[billIndex];
    string months = monthsText(billMonths[billIndex]);

    lines[lineCount++] = string(52, '=');
    lines[lineCount++] = centerInWidth("VYTRON FITNESS", 52);
    lines[lineCount++] = centerInWidth("Membership Bill", 52);
    lines[lineCount++] = string(52, '=');
    lines[lineCount++] = receiptRow("Bill No", intToStr(billNo[billIndex]));
    lines[lineCount++] = receiptRow("Member", intToStr(billMember[billIndex]) + " - " + getMemberName(billMember[billIndex]));
    lines[lineCount++] = receiptRow("Plan", getPlanName(billPlan[billIndex]) + " (" + months + ")");
    lines[lineCount++] = receiptRow("Issue Date", prettyDate(billIssue[billIndex]));
    lines[lineCount++] = receiptRow("Due Date", prettyDate(billDue[billIndex]));
    lines[lineCount++] = string(52, '-');
    lines[lineCount++] = receiptRow("Monthly Fee", formatMoney(monthlyFee) + " x " + months);
    lines[lineCount++] = receiptRow("Amount", formatMoney(billAmount[billIndex]));
    lines[lineCount++] = receiptRow("Discount (" + intToStr(discountPercent) + "%)",
                            "- " + formatMoney(billDiscount[billIndex]));
    lines[lineCount++] = receiptRow("Late Fee", "+ " + formatMoney(billLate[billIndex]));
    lines[lineCount++] = string(52, '-');
    lines[lineCount++] = receiptRow("TOTAL", formatMoney(billTotal[billIndex]));
    lines[lineCount++] = string(52, '-');
    if (billStatus[billIndex] == "PAID") {
        lines[lineCount++] = receiptRow("Status", "PAID on " + prettyDate(billPaidOn[billIndex]) + " by " +
                                              billMethod[billIndex]);
    } else {
        lines[lineCount++] = receiptRow("Status", getBillStatusText(billIndex));
    }
    lines[lineCount++] = string(52, '=');
    return lineCount;
}

// Shows the bill on screen (the status line is colored).
void showBillDetails(int billIndex) {
    string lines[MAX_LINES];
    int count = buildReceipt(billIndex, lines);
    for (int i = 0; i < count; i++) {
        if (lines[i].find("Status") != string::npos) {
            setColor(statusColor(getBillStatusText(billIndex)));
        } else if (lines[i].find("TOTAL") != string::npos) {
            setColor(COLOR_BRIGHT);
        } else if (lines[i][0] == '=' || lines[i][0] == '-') {
            setColor(COLOR_DIM);
        }
        cout << "  " << lines[i] << endl;
        setColor(COLOR_NORMAL);
    }
}

// Writes the bill to data/receipts/Bill_5001.txt
void saveReceiptToFile(int billIndex) {
    string path = RECEIPT_FOLDER + "/Bill_" + intToStr(billNo[billIndex]) + ".txt";
    ofstream file(path.c_str());
    if (!file) {
        showError("Could not create " + path + ".");
        return;
    }
    string lines[MAX_LINES];
    int count = buildReceipt(billIndex, lines);
    for (int i = 0; i < count; i++) {
        file << lines[i] << endl;
    }
    file << endl << "  Printed on " << prettyDate(getToday()) << " at " << getCurrentTime() << endl;
    file.close();
    showSuccess("Receipt saved to " + path);
}

// Shows a bill, then offers to save it as a text file.
void viewBillWithSaveOption(int billIndex) {
    cout << endl;
    showBillDetails(billIndex);
    cout << endl;
    if (confirmYesNo("Save this bill as a text file? (Y/N): ")) {
        saveReceiptToFile(billIndex);
    }
}

// Shows the payment methods and returns "Cash", "Card" or "Online".
// Only admins can take cash. Returns "" if cancelled.
string choosePaymentMethod(bool byAdmin) {
    printSubTitle("Payment method");
    if (byAdmin) {
        printMenuOption(1, "Cash");
        printMenuOption(2, "Debit / Credit Card");
        printMenuOption(3, "Online Transfer (JazzCash / Easypaisa / Bank)");
        printMenuOption(0, "Cancel");
        switch (readMenuChoice(3)) {
            case 1: return "Cash";
            case 2: return "Card";
            case 3: return "Online";
        }
    } else {
        printMenuOption(1, "Debit / Credit Card");
        printMenuOption(2, "Online Transfer (JazzCash / Easypaisa / Bank)");
        printMenuOption(0, "Cancel");
        switch (readMenuChoice(2)) {
            case 1: return "Card";
            case 2: return "Online";
        }
    }
    return "";
}

// Marks a bill as paid today and saves it. Returns true if the file was saved.
bool markBillPaid(int billIndex, string method) {
    billStatus[billIndex] = "PAID";
    billPaidOn[billIndex] = getToday();
    billMethod[billIndex] = method;
    return saveBills();
}

// Tells the user if this payment removed the block on the member.
void showUnblockedMessage(int billIndex) {
    int memberIndex = findMemberIndex(billMember[billIndex]);
    if (memberIndex == -1 || billLate[billIndex] == 0) {
        return;
    }
    if (getMemberStatus(memberIndex) == "ACTIVE") {
        showSuccess("The member is no longer blocked and can check in again.");
    }
}

// The full payment screen: show bill, choose method, confirm, save, receipt.
// byAdmin is true at the front desk and false when the member pays.
void payBill(int billIndex, bool byAdmin) {
    printHeader("Pay Bill #" + intToStr(billNo[billIndex]));
    if (billStatus[billIndex] == "PAID") {
        showError("Bill #" + intToStr(billNo[billIndex]) + " is already paid.");
        pauseScreen();
        return;
    }
    showBillDetails(billIndex);
    cout << endl;
    string method = choosePaymentMethod(byAdmin);
    if (method == "") {
        showCancelled();
        return;
    }
    if (!confirmYesNo("Confirm payment of " + formatMoney(billTotal[billIndex]) + " by " + method +
                      "? (Y/N): ")) {
        showCancelled();
        return;
    }
    if (!markBillPaid(billIndex, method)) {
        pauseScreen();
        return;
    }
    cout << endl;
    showSuccess("Payment of " + formatMoney(billTotal[billIndex]) + " received. Thank you!");
    showUnblockedMessage(billIndex);
    cout << endl;
    if (confirmYesNo("Save the receipt as a text file? (Y/N): ")) {
        saveReceiptToFile(billIndex);
    }
    pauseScreen();
}

// Prints the column titles of the bill table.
void printBillHeading() {
    printTableHeading("  Bill#  Member  Name              Plan      Mon         Total  Due Date     Status");
}

// Prints one bill as a table row.
void printBillRow(int billIndex) {
    cout << "  " << left << setw(7) << billNo[billIndex] << setw(8) << billMember[billIndex] << setw(18)
         << fitText(getMemberName(billMember[billIndex]), 18) << setw(10)
         << fitText(getPlanName(billPlan[billIndex]), 10) << setw(4) << billMonths[billIndex] << right << setw(13)
         << formatMoney(billTotal[billIndex]) << "  " << left << setw(13) << prettyDate(billDue[billIndex]);
    printStatus(getBillStatusText(billIndex), 9);
    cout << endl;
}

// Decides if a bill belongs in the chosen list.
// filter: 1 = all, 2 = paid, 3 = unpaid (not late), 4 = overdue
bool billMatchesFilter(int billIndex, int filter) {
    string status = getBillStatusText(billIndex);
    switch (filter) {
        case 1: return true;
        case 2: return status == "PAID";
        case 3: return status == "UNPAID";
        case 4: return status == "OVERDUE";
    }
    return false;
}

// Lists all bills that match the filter, newest first, with their total.
void listBills(int filter) {
    string titles[5] = {"", "All Bills", "Paid Bills", "Unpaid Bills", "Overdue Bills"};
    printHeader(titles[filter]);
    printBillHeading();
    int shown = 0;
    int sum = 0;
    for (int i = billCount - 1; i >= 0; i--) {   // last bill first
        if (!billMatchesFilter(i, filter)) {
            continue;
        }
        if (!continueList(shown)) {
            break;
        }
        printBillRow(i);
        shown++;
        sum += billTotal[i];
    }
    if (shown == 0) {
        showInfo("No bills found.");
    } else {
        setColor(COLOR_DIM);
        printLine('-');
        setColor(COLOR_BRIGHT);
        cout << "  Bills shown: " << shown << "     Total of shown bills: " << formatMoney(sum)
             << endl;
        setColor(COLOR_NORMAL);
    }
    pauseScreen();
}

// Lists every bill of one member with totals. Returns the number of bills.
int showMemberBills(int memberIdValue) {
    printBillHeading();
    int count = 0;
    int paid = 0;
    int pending = 0;
    for (int i = billCount - 1; i >= 0; i--) {
        if (billMember[i] != memberIdValue) {
            continue;
        }
        printBillRow(i);
        count++;
        if (billStatus[i] == "PAID") {
            paid += billTotal[i];
        } else {
            pending += billTotal[i];
        }
    }
    if (count == 0) {
        showInfo("No bills found.");
        return 0;
    }
    setColor(COLOR_DIM);
    printLine('-');
    setColor(COLOR_SUCCESS);
    cout << "  Total paid: " << formatMoney(paid);
    if (pending > 0) {
        setColor(COLOR_WARNING);
    }
    cout << "     Amount pending: " << formatMoney(pending) << endl;
    setColor(COLOR_NORMAL);
    return count;
}

// Asks for a bill number that belongs to the given member (0 = any member).
// Returns the bill index, or -1 if cancelled.
int askForBill(string prompt, int onlyMemberId) {
    while (true) {
        int number = readInt(prompt, 0, 999999999);
        if (number == 0) {
            return -1;
        }
        int billIndex = findBillIndex(number);
        if (billIndex == -1 || (onlyMemberId > 0 && billMember[billIndex] != onlyMemberId)) {
            showError("Bill #" + intToStr(number) + " was not found. Try again or type 0.");
            continue;
        }
        return billIndex;
    }
}

// Counts the bills with a status (PAID, UNPAID or OVERDUE).
int countBills(string status) {
    int count = 0;
    for (int i = 0; i < billCount; i++) {
        if (getBillStatusText(i) == status) {
            count++;
        }
    }
    return count;
}

// Adds up the totals of the bills with a status (PAID, UNPAID or OVERDUE).
int sumBills(string status) {
    int sum = 0;
    for (int i = 0; i < billCount; i++) {
        if (getBillStatusText(i) == status) {
            sum += billTotal[i];
        }
    }
    return sum;
}

// Money received in the current month. A date like 2026-12-08 belongs to the
// month when its first 7 characters ("2026-12") are the same as today's.
int collectedThisMonth() {
    string thisMonth = getToday().substr(0, 7);
    int sum = 0;
    for (int i = 0; i < billCount; i++) {
        if (billStatus[i] == "PAID" && billPaidOn[i].substr(0, 7) == thisMonth) {
            sum += billTotal[i];
        }
    }
    return sum;
}

// Late fees that members have actually paid.
int lateFeesCollected() {
    int sum = 0;
    for (int i = 0; i < billCount; i++) {
        if (billStatus[i] == "PAID") {
            sum += billLate[i];
        }
    }
    return sum;
}

// Discounts given on all bills together.
int totalDiscounts() {
    int sum = 0;
    for (int i = 0; i < billCount; i++) {
        sum += billDiscount[i];
    }
    return sum;
}

// Table with the number of paid bills and the money collected for each plan.
void showRevenueByPlan() {
    printSubTitle("Money collected by plan");
    printTableHeading("  Plan            Paid Bills         Collected");
    for (int planIndex = 0; planIndex < planCount; planIndex++) {
        int bills = 0;
        int amount = 0;
        for (int i = 0; i < billCount; i++) {
            if (billPlan[i] == planId[planIndex] && billStatus[i] == "PAID") {
                bills++;
                amount += billTotal[i];
            }
        }
        cout << "  " << left << setw(16) << planName[planIndex] << right << setw(10) << bills
             << setw(18) << formatMoney(amount) << left << endl;
    }
}

// Admin option: one page with all the money totals of the gym.
void revenueSummary() {
    printHeader("Revenue Summary");
    printLabel("Total bills", intToStr(billCount));
    printLabel("Collected",
               formatMoney(sumBills("PAID")) + "  (" + intToStr(countBills("PAID")) + " bills)");
    printLabel("Collected this month", formatMoney(collectedThisMonth()));
    printLabel("Waiting (not late)",
               formatMoney(sumBills("UNPAID")) + "  (" + intToStr(countBills("UNPAID")) + " bills)");
    printLabel("Overdue", formatMoney(sumBills("OVERDUE")) + "  (" +
                              intToStr(countBills("OVERDUE")) + " bills)");
    printLabel("Late fees collected", formatMoney(lateFeesCollected()));
    printLabel("Discounts given", formatMoney(totalDiscounts()));
    cout << endl;
    showRevenueByPlan();
    pauseScreen();
}

// Admin option: changes the late fee used for bills that become late.
void changeLateFee() {
    printHeader("Change Late Fee");
    printLabel("Current late fee", formatMoney(lateFeeAmount));
    showInfo("The late fee is added once to a bill that is not paid by its due date.");
    cout << endl;
    string text = readLine("New late fee (0 to 5000), or press Enter to cancel: ");
    int fee = strToInt(text);
    if (text == "") {
        showCancelled();
        return;
    }
    if (fee < 0 || fee > 5000) {
        showError("The late fee must be a whole number from 0 to 5000.");
        pauseScreen();
        return;
    }
    lateFeeAmount = fee;
    if (saveSettings()) {
        showSuccess("Late fee set to " + formatMoney(fee) + ". It applies to bills that become late from now on.");
    }
    pauseScreen();
}


// ============================================================================
// SECTION 12 : RENEW / CHANGE MEMBERSHIP
// ----------------------------------------------------------------------------

// Same plan  : the new period starts when the current one ends (no days lost).
// Other plan : the new plan starts today.
// A new unpaid bill is created in both cases.
// ============================================================================

// Shows the member's plan and due date before renewing.
void showCurrentMembership(int memberIndex) {
    printLabel("Member", intToStr(memId[memberIndex]) + " - " + memName[memberIndex]);
    printLabel("Current plan", getPlanName(memPlan[memberIndex]));
    printLabel("Membership ends", prettyDate(memExpiry[memberIndex]) + "  (" +
                                      daysLeftText(memExpiry[memberIndex]) + ")");
    cout << endl;
}

// Rule: an old bill must be paid before renewing.
// Shows the unpaid bill and returns true if there is one.
bool hasUnpaidBill(int memberIndex) {
    int billIndex = findUnpaidBill(memId[memberIndex]);
    if (billIndex == -1) {
        return false;
    }
    showError("Bill #" + intToStr(billNo[billIndex]) + " of " + formatMoney(billTotal[billIndex]) +
              " is still unpaid.");
    showInfo("Please pay it first, then renew.");
    pauseScreen();
    return true;
}

// Decides the first day of the new period.
// Same plan that is still running: starts when the old one ends. Otherwise: today.
string getRenewalStart(int memberIndex, int planIndex) {
    bool samePlan = planId[planIndex] == memPlan[memberIndex];
    if (samePlan && memExpiry[memberIndex] > getToday()) {
        return memExpiry[memberIndex];
    }
    return getToday();
}

// Shows the new plan, dates and price so the user can check them.
void showRenewalSummary(int memberIndex, int planIndex, int durationIndex) {
    string newStart = getRenewalStart(memberIndex, planIndex);
    string newExpiry = addMonths(newStart, DURATION_MONTHS[durationIndex]);
    printHeader("Renew / Change Plan - Confirm");
    printLabel("Member", intToStr(memId[memberIndex]) + " - " + memName[memberIndex]);
    printLabel("New plan", planName[planIndex]);
    printLabel("Duration", intToStr(DURATION_MONTHS[durationIndex]) + " month(s)");
    printLabel("Starts on", prettyDate(newStart));
    printLabel("Ends on", prettyDate(newExpiry));
    printLabel("Amount to pay", formatMoney(durationPrice(planIndex, durationIndex)));
    printLabel("Pay before", prettyDate(addDays(getToday(), GRACE_DAYS)));
    if (planId[planIndex] != memPlan[memberIndex] && memExpiry[memberIndex] > getToday()) {
        cout << endl;
        showWarning("Changing plan starts the new plan today. Remaining days of the old plan are not carried over.");
    }
    cout << endl;
}

// Writes the new plan and dates into the member arrays.
void updateMembership(int memberIndex, int planIndex, int durationIndex) {
    string newStart = getRenewalStart(memberIndex, planIndex);
    memPlan[memberIndex] = planId[planIndex];
    memMonths[memberIndex] = DURATION_MONTHS[durationIndex];
    memStart[memberIndex] = newStart;
    memExpiry[memberIndex] = addMonths(newStart, DURATION_MONTHS[durationIndex]);
}

// Asks if the new bill should be paid now or later.
void offerRenewalPayment(int billIndex, bool byAdmin) {
    cout << endl;
    if (confirmYesNo("Pay this bill now? (Y/N): ")) {
        payBill(billIndex, byAdmin);
    } else {
        showInfo("Bill #" + intToStr(billNo[billIndex]) + " is saved as unpaid. Pay it before " +
                 prettyDate(billDue[billIndex]) + ".");
        pauseScreen();
    }
}

// The full renewal screen. Used by admins and by members (byAdmin = false).
void renewMembership(int memberIndex, bool byAdmin) {
    printHeader("Renew / Change Plan");
    showCurrentMembership(memberIndex);
    if (hasUnpaidBill(memberIndex)) {
        return;
    }
    int planIndex = choosePlan(memPlan[memberIndex]);
    if (planIndex < 0) {
        showCancelled();
        return;
    }
    int durationIndex = chooseDuration(planIndex);
    if (durationIndex < 0) {
        showCancelled();
        return;
    }
    showRenewalSummary(memberIndex, planIndex, durationIndex);
    if (!confirmYesNo("Create this bill? (Y/N): ")) {
        showCancelled();
        return;
    }
    int billIndex = createBill(memId[memberIndex], planIndex, durationIndex);
    if (billIndex == -1) {
        pauseScreen();
        return;
    }
    updateMembership(memberIndex, planIndex, durationIndex);
    if (saveBills() && saveMembers()) {
        showSuccess("Membership updated. Bill #" + intToStr(billNo[billIndex]) + " created.");
    }
    offerRenewalPayment(billIndex, byAdmin);
}


// ############################################################################
// ############################################################################
//   PART 4 OF 5 : ATTENDANCE AND MEMBER MANAGEMENT
// ############################################################################
// ############################################################################

// ============================================================================
// SECTION 13 : ATTENDANCE (CHECK IN / CHECK OUT)
// ============================================================================

// Checks the rules for entering the gym. Shows the reason if the member is
// refused. Returns true if the member may check in.
bool canCheckIn(int memberIndex) {
    int openVisit = findOpenVisit(memId[memberIndex]);
    if (openVisit != -1) {
        showError(memName[memberIndex] + " is already checked in since " + attIn[openVisit] + ".");
        return false;
    }
    int overdue = findOverdueBill(memId[memberIndex]);
    if (overdue != -1) {
        showError("Check-in blocked: bill #" + intToStr(billNo[overdue]) + " of " +
                  formatMoney(billTotal[overdue]) + " was due on " +
                  prettyDate(billDue[overdue]) + ".");
        showInfo("Pay the overdue bill to continue using the gym.");
        return false;
    }
    if (memExpiry[memberIndex] < getToday()) {
        showError("Check-in blocked: the membership ended on " +
                  prettyDate(memExpiry[memberIndex]) + ".");
        showInfo("Renew the membership to continue using the gym.");
        return false;
    }
    if (attCount >= MAX_ATTENDANCE) {
        showError("Attendance storage is full.");
        return false;
    }
    return true;
}

// Checks a member in: adds a new visit with today's date and the current time.
void checkIn(int memberIndex) {
    if (!canCheckIn(memberIndex)) {
        return;
    }
    int visitIndex = attCount;
    attNo[visitIndex] = nextAttendanceNo();
    attMember[visitIndex] = memId[memberIndex];
    attDate[visitIndex] = getToday();
    attIn[visitIndex] = getCurrentTime();
    attOut[visitIndex] = "-";   // "-" means the member is still inside
    attCount++;
    if (!saveAttendance()) {
        return;
    }
    showSuccess(memName[memberIndex] + " checked in at " + attIn[visitIndex] +
                ". Have a great workout!");
    int days = daysBetween(getToday(), memExpiry[memberIndex]);
    if (days <= 7) {
        showWarning("Membership ends in " + intToStr(days) + " day(s). Please renew soon.");
    }
}

// Minutes a member spent in the gym during one finished visit.
int visitMinutes(int visitIndex) {
    return timeToMinutes(attOut[visitIndex]) - timeToMinutes(attIn[visitIndex]);
}

// Checks a member out: writes the current time into the open visit.
void checkOut(int memberIndex) {
    int visitIndex = findOpenVisit(memId[memberIndex]);
    if (visitIndex == -1) {
        showError(memName[memberIndex] + " is not checked in right now.");
        return;
    }
    attOut[visitIndex] = getCurrentTime();
    if (!saveAttendance()) {
        return;
    }
    showSuccess(memName[memberIndex] + " checked out at " + attOut[visitIndex] +
                ". Time spent: " + durationText(visitMinutes(visitIndex)) + ".");
}

// Counts the members who are in the gym right now.
int countMembersInside() {
    int count = 0;
    for (int i = 0; i < attCount; i++) {
        if (attOut[i] == "-") {
            count++;
        }
    }
    return count;
}

// Admin option: table of the members who have not checked out yet.
void showWhoIsInside() {
    printHeader("Who Is In The Gym Now");
    printTableHeading("  Record  Member  Name                      Plan        Checked In  Time Inside");
    string now = getCurrentTime();
    int shown = 0;
    for (int i = 0; i < attCount; i++) {
        if (attOut[i] != "-") {
            continue;
        }
        int memberIndex = findMemberIndex(attMember[i]);
        string plan = "-";
        if (memberIndex != -1) {
            plan = getPlanName(memPlan[memberIndex]);
        }
        cout << "  " << left << setw(8) << attNo[i] << setw(8) << attMember[i] << setw(26)
             << fitText(getMemberName(attMember[i]), 26) << setw(12) << plan << setw(12)
             << attIn[i] << durationText(timeToMinutes(now) - timeToMinutes(attIn[i])) << endl;
        shown++;
    }
    if (shown == 0) {
        showInfo("Nobody is checked in right now.");
    } else {
        setColor(COLOR_DIM);
        printLine('-');
        setColor(COLOR_BRIGHT);
        cout << "  Members inside: " << shown << endl;
        setColor(COLOR_NORMAL);
    }
    pauseScreen();
}

// Admin option: all visits on one date.
void attendanceByDate() {
    printHeader("Attendance Log By Date");
    string date = readDate("Date (DD-MM-YYYY), Enter for today, 0 to cancel: ");
    if (date == "") {
        showCancelled();
        return;
    }
    printHeader("Attendance on " + prettyDate(date));
    printTableHeading("  Record  Member  Name                      Check In  Check Out  Time Spent");
    int shown = 0;
    int totalMinutes = 0;
    for (int i = 0; i < attCount; i++) {
        if (attDate[i] != date) {
            continue;
        }
        if (!continueList(shown)) {
            break;
        }
        cout << "  " << left << setw(8) << attNo[i] << setw(8) << attMember[i] << setw(26)
             << fitText(getMemberName(attMember[i]), 26) << setw(10) << attIn[i];
        if (attOut[i] == "-") {
            setColor(COLOR_SUCCESS);
            cout << setw(11) << "INSIDE" << "-" << endl;
            setColor(COLOR_NORMAL);
        } else {
            totalMinutes += visitMinutes(i);
            cout << setw(11) << attOut[i] << durationText(visitMinutes(i)) << endl;
        }
        shown++;
    }
    if (shown == 0) {
        showInfo("No visits on this date.");
    } else {
        setColor(COLOR_DIM);
        printLine('-');
        setColor(COLOR_BRIGHT);
        cout << "  Visits: " << shown << "     Total time in gym: " << durationText(totalMinutes)
             << endl;
        setColor(COLOR_NORMAL);
    }
    pauseScreen();
}

// Prints one visit as a table row: date, check in, check out, time spent.
void printVisitRow(int visitIndex) {
    cout << "  " << left << setw(14) << prettyDate(attDate[visitIndex]) << setw(10)
         << attIn[visitIndex];
    if (attOut[visitIndex] == "-") {
        setColor(COLOR_SUCCESS);
        cout << "INSIDE" << endl;
        setColor(COLOR_NORMAL);
    } else {
        cout << setw(11) << attOut[visitIndex] << durationText(visitMinutes(visitIndex)) << endl;
    }
}

// Counts all visits of one member.
int countVisits(int memberIdValue) {
    int count = 0;
    for (int i = 0; i < attCount; i++) {
        if (attMember[i] == memberIdValue) {
            count++;
        }
    }
    return count;
}

// Prints total visits, visits this month and the average time of one member.
void showVisitSummary(int memberIdValue) {
    string thisMonth = getToday().substr(0, 7);
    int monthVisits = 0;
    int finishedVisits = 0;
    int totalMinutes = 0;
    for (int i = 0; i < attCount; i++) {
        if (attMember[i] != memberIdValue) {
            continue;
        }
        if (attDate[i].substr(0, 7) == thisMonth) {
            monthVisits++;
        }
        if (attOut[i] != "-") {
            finishedVisits++;
            totalMinutes += visitMinutes(i);
        }
    }
    setColor(COLOR_DIM);
    printLine('-');
    setColor(COLOR_BRIGHT);
    cout << "  Total visits: " << countVisits(memberIdValue) << "     This month: " << monthVisits;
    if (finishedVisits > 0) {
        cout << "     Average time: " << durationText(totalMinutes / finishedVisits);
    }
    cout << endl;
    setColor(COLOR_NORMAL);
}

// All visits of one member, newest first, with a short summary.
void showMemberAttendance(int memberIdValue) {
    printTableHeading("  Date          Check In  Check Out  Time Spent");
    if (countVisits(memberIdValue) == 0) {
        showInfo("No gym visits recorded yet.");
        return;
    }
    int shown = 0;
    for (int i = attCount - 1; i >= 0; i--) {   // last visit first
        if (attMember[i] != memberIdValue) {
            continue;
        }
        if (!continueList(shown)) {
            break;
        }
        printVisitRow(i);
        shown++;
    }
    showVisitSummary(memberIdValue);
}


// ============================================================================
// SECTION 14 : MEMBER MANAGEMENT (ADMIN)
// ============================================================================

// ----- Input with validation. "0" means cancel. Empty means "keep old value"
// ----- when allowBlank is true (used while editing).

// Reads a name and repeats until it is valid.
string inputName(string prompt, bool allowBlank) {
    while (true) {
        string value = readLine(prompt);
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (isValidName(value)) {
            return properName(value);
        }
        showError("Name must be 3 to 30 characters: letters, spaces and dots only.");
    }
}

// Reads the gender as 1 or 2 and returns "Male" or "Female".
string inputGender(bool allowBlank) {
    while (true) {
        string value = readLine("Gender (1 = Male, 2 = Female): ");
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (value == "1") {
            return "Male";
        }
        if (value == "2") {
            return "Female";
        }
        showError("Type 1 for Male or 2 for Female.");
    }
}

// Reads a CNIC and repeats until it is valid and not used by another member.
string inputCnic(string prompt, int skipIndex, bool allowBlank) {
    while (true) {
        string value = readLine(prompt);
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (!isValidCnic(value)) {
            showError("CNIC must look like 35202-1234567-1 (13 digits with two dashes).");
            continue;
        }
        int owner = findMemberByCnic(value, skipIndex);
        if (owner != -1) {
            showError("This CNIC is already registered to member " + intToStr(memId[owner]) + ".");
            continue;
        }
        return value;
    }
}

// Reads a phone number and repeats until it is valid and not used already.
string inputPhone(string prompt, int skipIndex, bool allowBlank) {
    while (true) {
        string value = readLine(prompt);
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (!isValidPhone(value)) {
            showError("Phone must be 11 digits starting with 03, for example 03001234567.");
            continue;
        }
        int owner = findMemberByPhone(value, skipIndex);
        if (owner != -1) {
            showError("This phone number is already used by member " + intToStr(memId[owner]) + ".");
            continue;
        }
        return value;
    }
}

// Reads an email and repeats until it is valid and not used already.
string inputEmail(string prompt, int skipIndex, bool allowBlank) {
    while (true) {
        string value = toLowerCase(readLine(prompt));
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (!isValidEmail(value)) {
            showError("Please enter a valid email (up to 40 characters), for example ali.khan@gmail.com");
            continue;
        }
        int owner = findMemberByEmail(value, skipIndex);
        if (owner != -1) {
            showError("This email is already used by member " + intToStr(memId[owner]) + ".");
            continue;
        }
        return value;
    }
}

// Reads a password and repeats until it follows the password rule.
string inputPassword(string prompt, bool allowBlank) {
    while (true) {
        string value = readLine(prompt);
        if (value == "0" || (value == "" && allowBlank)) {
            return value;
        }
        if (isValidPassword(value)) {
            return value;
        }
        showError("Password must be 6 to 20 characters with at least one letter and one digit,");
        showError("and no spaces or | symbol.");
    }
}

// Asks the admin for a member ID. Returns the member index, or -1 if cancelled.
int askForMember(string prompt) {
    while (true) {
        int id = readInt(prompt, 0, 999999999);
        if (id == 0) {
            return -1;
        }
        int index = findMemberIndex(id);
        if (index != -1) {
            return index;
        }
        showError("No member found with ID " + intToStr(id) + ". Try again or type 0 to cancel.");
    }
}

// Prints the column titles of the member table.
void printMemberHeading() {
    printTableHeading("  ID     Name                    Phone         Plan       Expiry        Status");
}

// Prints one member as a table row.
void printMemberRow(int memberIndex) {
    cout << "  " << left << setw(7) << memId[memberIndex] << setw(24) << fitText(memName[memberIndex], 24) << setw(14)
         << memPhone[memberIndex] << setw(11) << fitText(getPlanName(memPlan[memberIndex]), 11) << setw(14)
         << prettyDate(memExpiry[memberIndex]);
    printStatus(getMemberStatus(memberIndex), 10);
    cout << endl;
}

// Prints ID, name, gender, CNIC, phone, email and joining date.
void showPersonalDetails(int memberIndex) {
    printSubTitle("Personal details");
    printLabel("Member ID", intToStr(memId[memberIndex]));
    printLabel("Name", memName[memberIndex]);
    printLabel("Gender", memGender[memberIndex]);
    printLabel("CNIC", memCnic[memberIndex]);
    printLabel("Phone", memPhone[memberIndex]);
    printLabel("Email", memEmail[memberIndex]);
    printLabel("Member since", prettyDate(memJoin[memberIndex]));
    cout << endl;
}

// Prints plan, price, dates, status and what the plan includes.
void showMembershipDetails(int memberIndex) {
    printSubTitle("Membership");
    int planIndex = findPlanIndex(memPlan[memberIndex]);
    string planText = getPlanName(memPlan[memberIndex]);
    if (planIndex != -1) {
        planText += "  (" + formatMoney(planPrice[planIndex]) + " per month)";
    }
    printLabel("Plan", planText);
    printLabel("Duration", intToStr(memMonths[memberIndex]) + " month(s)");
    printLabel("Started on", prettyDate(memStart[memberIndex]));
    printLabel("Next due date", prettyDate(memExpiry[memberIndex]) + "  (" +
                                    daysLeftText(memExpiry[memberIndex]) + ")");
    setColor(COLOR_DIM);
    cout << "  " << left << setw(20) << "Status" << ": ";
    printStatus(getMemberStatus(memberIndex), 10);
    cout << endl;
    int openVisit = findOpenVisit(memId[memberIndex]);
    if (openVisit != -1) {
        printLabel("In gym", "Yes, since " + attIn[openVisit]);
    }
    if (planIndex != -1) {
        cout << endl;
        printSubTitle("What is included");
        printPlanFeatures(planIndex, "    ");
    }
}

// Full profile: personal details followed by the membership.
void showMemberProfile(int memberIndex) {
    showPersonalDetails(memberIndex);
    showMembershipDetails(memberIndex);
}

// Checks that there is free space for one more member and one more bill.
bool hasSpaceForNewMember() {
    if (memberCount >= MAX_MEMBERS) {
        showError("Member limit reached (" + intToStr(MAX_MEMBERS) + "). Delete old members first.");
        return false;
    }
    if (billCount >= MAX_BILLS) {
        showError("Bill storage is full. Cannot register new members.");
        return false;
    }
    return true;
}

// Step 1: asks for the personal details and puts them in the first free place
// of the member arrays. That place is not counted as a member until step 3
// increases memberCount. Returns false if the admin typed 0 to cancel.
bool readMemberDetails(int newIndex) {
    memName[newIndex] = inputName("Full name               : ", false);
    if (memName[newIndex] == "0") {
        return false;
    }
    memGender[newIndex] = inputGender(false);
    if (memGender[newIndex] == "0") {
        return false;
    }
    memCnic[newIndex] = inputCnic("CNIC (12345-1234567-1)  : ", -1, false);
    if (memCnic[newIndex] == "0") {
        return false;
    }
    memPhone[newIndex] = inputPhone("Phone (03XXXXXXXXX)     : ", -1, false);
    if (memPhone[newIndex] == "0") {
        return false;
    }
    memEmail[newIndex] = inputEmail("Email                   : ", -1, false);
    if (memEmail[newIndex] == "0") {
        return false;
    }
    memPass[newIndex] = inputPassword("Password (letters+digits): ", false);
    return memPass[newIndex] != "0";
}

// Step 2: shows everything once more before saving.
void showNewMemberSummary(int newIndex, int planIndex, int durationIndex) {
    string today = getToday();
    string expiry = addMonths(today, DURATION_MONTHS[durationIndex]);
    printHeader("Register New Member - Confirm");
    printLabel("Name", memName[newIndex]);
    printLabel("Gender", memGender[newIndex]);
    printLabel("CNIC", memCnic[newIndex]);
    printLabel("Phone", memPhone[newIndex]);
    printLabel("Email", memEmail[newIndex]);
    printLabel("Plan", planName[planIndex]);
    printLabel("Duration", intToStr(DURATION_MONTHS[durationIndex]) + " month(s)");
    printLabel("Membership", prettyDate(today) + "  to  " + prettyDate(expiry));
    printLabel("First bill", formatMoney(durationPrice(planIndex, durationIndex)) +
                                 "  (pay before " + prettyDate(addDays(today, GRACE_DAYS)) + ")");
    cout << endl;
}

// Step 3: fills in the ID, plan and dates, then counts the new member.
void addMember(int newIndex, int planIndex, int durationIndex) {
    memId[newIndex] = nextMemberId();
    memPlan[newIndex] = planId[planIndex];
    memMonths[newIndex] = DURATION_MONTHS[durationIndex];
    memStart[newIndex] = getToday();
    memExpiry[newIndex] = addMonths(getToday(), DURATION_MONTHS[durationIndex]);
    memJoin[newIndex] = getToday();
    memberCount++;
}

// Step 4: asks if the first bill is paid now or later.
void offerFirstPayment(int billIndex) {
    if (confirmYesNo("Is the member paying the first bill now? (Y/N): ")) {
        payBill(billIndex, true);
    } else {
        showInfo("Bill #" + intToStr(billNo[billIndex]) + " is saved as unpaid.");
        pauseScreen();
    }
}

// Admin option: registers a new member by calling the four steps above.
void registerMember() {
    printHeader("Register New Member");
    if (!hasSpaceForNewMember()) {
        pauseScreen();
        return;
    }
    showInfo("Fill in the details below. Type 0 at any step to cancel.");
    cout << endl;
    int newIndex = memberCount;
    if (!readMemberDetails(newIndex)) {
        showCancelled();
        return;
    }
    cout << endl;
    int planIndex = choosePlan(-1);
    if (planIndex < 0) {
        showCancelled();
        return;
    }
    int durationIndex = chooseDuration(planIndex);
    if (durationIndex < 0) {
        showCancelled();
        return;
    }
    showNewMemberSummary(newIndex, planIndex, durationIndex);
    if (!confirmYesNo("Save this member? (Y/N): ")) {
        showCancelled();
        return;
    }
    addMember(newIndex, planIndex, durationIndex);
    int billIndex = createBill(memId[newIndex], planIndex, durationIndex);
    if (!saveMembers() || !saveBills()) {
        pauseScreen();
        return;
    }
    cout << endl;
    showSuccess("Member registered. Member ID: " + intToStr(memId[newIndex]));
    showInfo("The member can log in with ID " + intToStr(memId[newIndex]) + " or " +
             memEmail[newIndex] + " and the password.");
    cout << endl;
    offerFirstPayment(billIndex);
}

// Counts the members with a status (ACTIVE, EXPIRED or BLOCKED).
int countMembers(string status) {
    int count = 0;
    for (int i = 0; i < memberCount; i++) {
        if (getMemberStatus(i) == status) {
            count++;
        }
    }
    return count;
}

// Admin option: table of all members with the number of each status below it.
void listAllMembers() {
    printHeader("All Members (" + intToStr(memberCount) + ")");
    if (memberCount == 0) {
        showInfo("No members registered yet.");
        pauseScreen();
        return;
    }
    printMemberHeading();
    for (int i = 0; i < memberCount; i++) {
        if (!continueList(i)) {
            break;
        }
        printMemberRow(i);
    }
    setColor(COLOR_DIM);
    printLine('-');
    setColor(COLOR_SUCCESS);
    cout << "  Active: " << countMembers("ACTIVE");
    setColor(COLOR_ERROR);
    cout << "     Expired: " << countMembers("EXPIRED") << "     Blocked: "
         << countMembers("BLOCKED") << endl;
    setColor(COLOR_NORMAL);
    pauseScreen();
}

// True if the keyword is part of the member's name, CNIC, phone or email.
bool memberMatches(int memberIndex, string keyword) {
    return containsText(memName[memberIndex], keyword) ||
           containsText(memCnic[memberIndex], keyword) ||
           containsText(memPhone[memberIndex], keyword) ||
           containsText(memEmail[memberIndex], keyword);
}

// Admin option: finds members by any part of their details.
void searchMembers() {
    printHeader("Search Members");
    showInfo("Search by any part of a name, CNIC, phone number or email.");
    string keyword = readLine("Search for (0 to cancel): ");
    if (keyword == "0" || keyword == "") {
        showCancelled();
        return;
    }
    printHeader("Search Results for \"" + fitText(keyword, 30) + "\"");
    printMemberHeading();
    int found = 0;
    for (int i = 0; i < memberCount; i++) {
        if (!memberMatches(i, keyword)) {
            continue;
        }
        if (!continueList(found)) {
            break;
        }
        printMemberRow(i);
        found++;
    }
    if (found == 0) {
        showInfo("No member matches your search.");
    } else {
        setColor(COLOR_DIM);
        printLine('-');
        setColor(COLOR_BRIGHT);
        cout << "  Members found: " << found << endl;
        setColor(COLOR_NORMAL);
    }
    pauseScreen();
}

// Admin option: full profile, bills and visits of one member.
void viewMemberById() {
    printHeader("Member Details");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex == -1) {
        return;
    }
    printHeader("Member Details - " + memName[memberIndex]);
    showMemberProfile(memberIndex);
    cout << endl;
    printSubTitle("Bills");
    showMemberBills(memId[memberIndex]);
    pauseScreen();
    printHeader("Attendance - " + memName[memberIndex]);
    showMemberAttendance(memId[memberIndex]);
    pauseScreen();
}

// Shows the current details as a numbered list of things that can be edited.
void showEditOptions(int memberIndex) {
    printHeader("Edit Member - " + intToStr(memId[memberIndex]));
    printLabel("1. Name", memName[memberIndex]);
    printLabel("2. Gender", memGender[memberIndex]);
    printLabel("3. CNIC", memCnic[memberIndex]);
    printLabel("4. Phone", memPhone[memberIndex]);
    printLabel("5. Email", memEmail[memberIndex]);
    printLabel("6. Password", "(hidden)");
    cout << endl;
    showInfo("Plan changes are done from Membership Plans > Renew / Change Plan.");
    printMenuOption(0, "Done");
}

// Asks for the new value of the chosen field and checks it.
// Returns "" or "0" when nothing should change.
string readNewValue(int field, int memberIndex) {
    switch (field) {
        case 1: return inputName("New name: ", true);
        case 2: return inputGender(true);
        case 3: return inputCnic("New CNIC: ", memberIndex, true);
        case 4: return inputPhone("New phone: ", memberIndex, true);
        case 5: return inputEmail("New email: ", memberIndex, true);
        case 6: return inputPassword("New password: ", true);
    }
    return "";
}

// Puts the new value into the correct array.
void storeNewValue(int field, int memberIndex, string value) {
    switch (field) {
        case 1: memName[memberIndex] = value; break;
        case 2: memGender[memberIndex] = value; break;
        case 3: memCnic[memberIndex] = value; break;
        case 4: memPhone[memberIndex] = value; break;
        case 5: memEmail[memberIndex] = value; break;
        case 6: memPass[memberIndex] = value; break;
    }
}

// Admin option: edits one field at a time until the admin chooses Done.
void editMember() {
    printHeader("Edit Member");
    int memberIndex = askForMember("Member ID to edit (0 to cancel): ");
    if (memberIndex == -1) {
        return;
    }
    while (true) {
        showEditOptions(memberIndex);
        int field = readMenuChoice(6);
        if (field == 0) {
            return;
        }
        cout << endl;
        showInfo("Press Enter without typing to keep the old value.");
        string value = readNewValue(field, memberIndex);
        if (value == "" || value == "0") {
            showWarning("No change made.");
        } else {
            storeNewValue(field, memberIndex, value);
            if (saveMembers()) {
                showSuccess("Member updated and saved.");
            }
        }
        pauseScreen();
    }
}

// Copies member "from" into position "to" (used when deleting).
void copyMember(int to, int from) {
    memId[to] = memId[from];
    memName[to] = memName[from];
    memGender[to] = memGender[from];
    memCnic[to] = memCnic[from];
    memPhone[to] = memPhone[from];
    memEmail[to] = memEmail[from];
    memPass[to] = memPass[from];
    memPlan[to] = memPlan[from];
    memMonths[to] = memMonths[from];
    memStart[to] = memStart[from];
    memExpiry[to] = memExpiry[from];
    memJoin[to] = memJoin[from];
}

// Copies bill "from" into position "to" (used when deleting).
void copyBill(int to, int from) {
    billNo[to] = billNo[from];
    billMember[to] = billMember[from];
    billPlan[to] = billPlan[from];
    billMonths[to] = billMonths[from];
    billAmount[to] = billAmount[from];
    billDiscount[to] = billDiscount[from];
    billLate[to] = billLate[from];
    billTotal[to] = billTotal[from];
    billIssue[to] = billIssue[from];
    billDue[to] = billDue[from];
    billStatus[to] = billStatus[from];
    billPaidOn[to] = billPaidOn[from];
    billMethod[to] = billMethod[from];
}

// Copies visit "from" into position "to" (used when deleting).
void copyAttendance(int to, int from) {
    attNo[to] = attNo[from];
    attMember[to] = attMember[from];
    attDate[to] = attDate[from];
    attIn[to] = attIn[from];
    attOut[to] = attOut[from];
}

// Counts the bills of one member. With onlyUnpaid = true, paid bills are ignored.
int countMemberBills(int memberIdValue, bool onlyUnpaid) {
    int count = 0;
    for (int i = 0; i < billCount; i++) {
        if (billMember[i] != memberIdValue) {
            continue;
        }
        if (!onlyUnpaid || billStatus[i] == "UNPAID") {
            count++;
        }
    }
    return count;
}

// Shows what will be removed and warns the admin.
void showDeleteWarning(int memberIndex) {
    int idValue = memId[memberIndex];
    int unpaid = countMemberBills(idValue, true);
    cout << endl;
    printLabel("Member", intToStr(idValue) + " - " + memName[memberIndex]);
    printLabel("Phone", memPhone[memberIndex]);
    printLabel("Plan", getPlanName(memPlan[memberIndex]));
    printLabel("Bills", intToStr(countMemberBills(idValue, false)) + " (" + intToStr(unpaid) +
                            " unpaid)");
    printLabel("Gym visits", intToStr(countVisits(idValue)));
    cout << endl;
    showWarning("This removes the member together with all of their bills and visits.");
    if (unpaid > 0) {
        showWarning("This member still has unpaid bills!");
    }
}

// Removes a member by moving everyone after them one place to the left.
void removeMember(int memberIndex) {
    for (int i = memberIndex; i < memberCount - 1; i++) {
        copyMember(i, i + 1);
    }
    memberCount--;
}

// Removes all bills of one member. Bills of other members are moved to the
// front of the array. "keep" is the next place to put a bill we want to keep.
void removeBillsOf(int memberIdValue) {
    int keep = 0;
    for (int i = 0; i < billCount; i++) {
        if (billMember[i] != memberIdValue) {
            copyBill(keep, i);
            keep++;
        }
    }
    billCount = keep;
}

// Removes all visits of one member in the same way.
void removeVisitsOf(int memberIdValue) {
    int keep = 0;
    for (int i = 0; i < attCount; i++) {
        if (attMember[i] != memberIdValue) {
            copyAttendance(keep, i);
            keep++;
        }
    }
    attCount = keep;
}

// Admin option: deletes a member after the word DELETE is typed.
void deleteMember() {
    printHeader("Delete Member");
    int memberIndex = askForMember("Member ID to delete (0 to cancel): ");
    if (memberIndex == -1) {
        return;
    }
    showDeleteWarning(memberIndex);
    string answer = readLine("Type DELETE (in capitals) to confirm, anything else to cancel: ");
    if (answer != "DELETE") {
        showCancelled();
        return;
    }
    int idValue = memId[memberIndex];   // remember the ID before the member is removed
    removeMember(memberIndex);
    removeBillsOf(idValue);
    removeVisitsOf(idValue);
    if (saveMembers() && saveBills() && saveAttendance()) {
        showSuccess("Member " + intToStr(idValue) + " and all related records were deleted.");
    }
    pauseScreen();
}


// ############################################################################
// ############################################################################
//   PART 5 OF 5 : DUE DATES, DASHBOARD, MENUS AND LOGIN
// ############################################################################
// ############################################################################

// ============================================================================
// SECTION 15 : DUE DATES AND ALERTS
// ============================================================================

// Admin option: members whose membership ends within 7 days.
void membershipsEndingSoon() {
    printHeader("Memberships Ending In The Next 7 Days");
    printTableHeading("  ID     Name                    Phone         Plan       Ends On       Days Left");
    string today = getToday();
    int shown = 0;
    for (int i = 0; i < memberCount; i++) {
        int days = daysBetween(today, memExpiry[i]);
        if (days < 0 || days > 7) {
            continue;
        }
        cout << "  " << left << setw(7) << memId[i] << setw(24) << fitText(memName[i], 24)
             << setw(14) << memPhone[i] << setw(11) << fitText(getPlanName(memPlan[i]), 11)
             << setw(14) << prettyDate(memExpiry[i]);
        setColor(COLOR_WARNING);
        cout << days << endl;
        setColor(COLOR_NORMAL);
        shown++;
    }
    if (shown == 0) {
        showInfo("No membership ends in the next 7 days.");
    }
    pauseScreen();
}

// Admin option: members whose membership has already ended.
void expiredMemberships() {
    printHeader("Expired Memberships");
    printTableHeading("  ID     Name                    Phone         Plan       Ended On      Days Ago");
    string today = getToday();
    int shown = 0;
    for (int i = 0; i < memberCount; i++) {
        if (memExpiry[i] >= today) {
            continue;
        }
        if (!continueList(shown)) {
            break;
        }
        cout << "  " << left << setw(7) << memId[i] << setw(24) << fitText(memName[i], 24)
             << setw(14) << memPhone[i] << setw(11) << fitText(getPlanName(memPlan[i]), 11)
             << setw(14) << prettyDate(memExpiry[i]);
        setColor(COLOR_ERROR);
        cout << daysBetween(memExpiry[i], today) << endl;
        setColor(COLOR_NORMAL);
        shown++;
    }
    if (shown == 0) {
        showInfo("No expired memberships.");
    }
    pauseScreen();
}

// Admin option: all overdue bills with the phone number to call.
void overdueBillsReport() {
    printHeader("Overdue Bills (Members Blocked)");
    printTableHeading("  Bill#  Member  Name                    Phone              Total  Due Date     Late");
    string today = getToday();
    int shown = 0;
    int sum = 0;
    for (int i = 0; i < billCount; i++) {
        if (!isBillOverdue(i)) {
            continue;
        }
        int memberIndex = findMemberIndex(billMember[i]);
        string phone = "-";
        if (memberIndex != -1) {
            phone = memPhone[memberIndex];
        }
        cout << "  " << left << setw(7) << billNo[i] << setw(8) << billMember[i] << setw(24)
             << fitText(getMemberName(billMember[i]), 24) << setw(12) << phone << right
             << setw(13) << formatMoney(billTotal[i]) << "  " << left << setw(13)
             << prettyDate(billDue[i]);
        setColor(COLOR_ERROR);
        cout << daysBetween(billDue[i], today) << " days" << endl;
        setColor(COLOR_NORMAL);
        shown++;
        sum += billTotal[i];
    }
    if (shown == 0) {
        showSuccess("No overdue bills. Everyone has paid on time.");
    } else {
        setColor(COLOR_DIM);
        printLine('-');
        setColor(COLOR_ERROR);
        cout << "  Overdue bills: " << shown << "     Amount to collect: " << formatMoney(sum)
             << endl;
        setColor(COLOR_NORMAL);
    }
    pauseScreen();
}

// Bubble sort: arranges member positions so the nearest due date comes first.
// Only the "order" array is sorted, so the member arrays stay as they are.
void sortByDueDate(int order[]) {
    for (int i = 0; i < memberCount; i++) {
        order[i] = i;
    }
    for (int pass = 0; pass < memberCount - 1; pass++) {
        for (int j = 0; j < memberCount - 1 - pass; j++) {
            if (memExpiry[order[j]] > memExpiry[order[j + 1]]) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }
}

// Admin option: all members sorted by due date, nearest first.
void allDueDatesSorted() {
    printHeader("All Members By Due Date");
    int order[MAX_MEMBERS];
    sortByDueDate(order);
    printTableHeading("  ID     Name                    Plan       Due Date      Remaining           Status");
    for (int position = 0; position < memberCount; position++) {
        if (!continueList(position)) {
            break;
        }
        int memberIndex = order[position];
        cout << "  " << left << setw(7) << memId[memberIndex] << setw(24)
             << fitText(memName[memberIndex], 24) << setw(11)
             << fitText(getPlanName(memPlan[memberIndex]), 11) << setw(14)
             << prettyDate(memExpiry[memberIndex]) << setw(20)
             << daysLeftText(memExpiry[memberIndex]);
        printStatus(getMemberStatus(memberIndex), 9);
        cout << endl;
    }
    if (memberCount == 0) {
        showInfo("No members registered yet.");
    }
    pauseScreen();
}


// ============================================================================
// SECTION 16 : DASHBOARD AND ADMIN SETTINGS
// ============================================================================

// Counts memberships that end within the next 7 days.
int countEndingSoon() {
    int count = 0;
    for (int i = 0; i < memberCount; i++) {
        int days = daysBetween(getToday(), memExpiry[i]);
        if (days >= 0 && days <= 7) {
            count++;
        }
    }
    return count;
}

// Counts the check-ins made today.
int countVisitsToday() {
    int count = 0;
    for (int i = 0; i < attCount; i++) {
        if (attDate[i] == getToday()) {
            count++;
        }
    }
    return count;
}

// Dashboard part 1: how many members of each kind.
void showMemberNumbers() {
    printSubTitle("Members");
    printLabel("Total members", intToStr(memberCount));
    printLabel("Active", intToStr(countMembers("ACTIVE")));
    printLabel("Expired", intToStr(countMembers("EXPIRED")));
    printLabel("Blocked (overdue)", intToStr(countMembers("BLOCKED")));
    printLabel("Ending in 7 days", intToStr(countEndingSoon()));
    cout << endl;
}

// Dashboard part 2: visits today.
void showTodayNumbers() {
    printSubTitle("Today");
    printLabel("In the gym now", intToStr(countMembersInside()));
    printLabel("Check-ins today", intToStr(countVisitsToday()));
    cout << endl;
}

// Dashboard part 3: money. Unpaid includes the overdue bills.
void showMoneyNumbers() {
    int unpaidCount = countBills("UNPAID") + countBills("OVERDUE");
    int unpaidSum = sumBills("UNPAID") + sumBills("OVERDUE");
    printSubTitle("Money");
    printLabel("Collected this month", formatMoney(collectedThisMonth()));
    printLabel("Unpaid bills", intToStr(unpaidCount) + "  (" + formatMoney(unpaidSum) + ")");
    printLabel("Overdue bills", intToStr(countBills("OVERDUE")));
    cout << endl;
}

// Dashboard part 4: a small bar chart, one # for each member on the plan.
void showPlanChart() {
    printSubTitle("Members per plan");
    for (int planIndex = 0; planIndex < planCount; planIndex++) {
        int count = 0;
        for (int i = 0; i < memberCount; i++) {
            if (memPlan[i] == planId[planIndex]) {
                count++;
            }
        }
        int barLength = count;
        if (barLength > 50) {
            barLength = 50;   // keep the bar inside the screen
        }
        cout << "  " << left << setw(12) << planName[planIndex] << right << setw(4) << count << "  ";
        setColor(COLOR_SUCCESS);
        cout << string(barLength, '#') << endl;
        setColor(COLOR_NORMAL);
    }
    cout << left;
}

// Admin option: one page with the most important numbers of the gym.
void showDashboard() {
    printHeader("Dashboard");
    showMemberNumbers();
    showTodayNumbers();
    showMoneyNumbers();
    showPlanChart();
    pauseScreen();
}

// Used by admins and members to change their own password.
// Asks for the old password once and the new one twice.
// Returns the new password, or "" if nothing should change.
string readChangedPassword(string currentPassword) {
    string oldPassword = readLine("Current password (0 to cancel): ");
    if (oldPassword == "0") {
        showCancelled();
        return "";
    }
    if (oldPassword != currentPassword) {
        showError("The current password is wrong.");
        pauseScreen();
        return "";
    }
    string newPassword = inputPassword("New password: ", false);
    if (newPassword == "0") {
        showCancelled();
        return "";
    }
    string again = readLine("Type the new password again: ");
    if (again != newPassword) {
        showError("The two passwords do not match. Nothing was changed.");
        pauseScreen();
        return "";
    }
    return newPassword;
}

// Admin option: changes the password of the admin who is logged in.
void changeAdminPassword(int adminIndex) {
    printHeader("Change My Password");
    string newPassword = readChangedPassword(adminPass[adminIndex]);
    if (newPassword == "") {
        return;
    }
    adminPass[adminIndex] = newPassword;
    if (saveAdmins()) {
        showSuccess("Password changed.");
    }
    pauseScreen();
}

// Keeps asking until a correct and unused username is typed. Returns "0" to cancel.
string readNewUsername() {
    while (true) {
        string username = readLine("Username (4 to 20 letters, digits or _): ");
        if (username == "0") {
            return "0";
        }
        if (!isValidUsername(username)) {
            showError("Use 4 to 20 letters, digits or underscore.");
        } else if (findAdminIndex(username) != -1) {
            showError("This username is already taken.");
        } else {
            return username;
        }
    }
}

// Admin option: adds another admin account.
void addAdmin() {
    printHeader("Add New Admin");
    if (adminCount >= MAX_ADMINS) {
        showError("You can have at most " + intToStr(MAX_ADMINS) + " admins.");
        pauseScreen();
        return;
    }
    showInfo("Type 0 at any step to cancel.");
    string username = readNewUsername();
    if (username == "0") {
        showCancelled();
        return;
    }
    string name = inputName("Full name: ", false);
    if (name == "0") {
        showCancelled();
        return;
    }
    string password = inputPassword("Password: ", false);
    if (password == "0") {
        showCancelled();
        return;
    }
    adminUser[adminCount] = username;
    adminName[adminCount] = name;
    adminPass[adminCount] = password;
    adminCount++;
    if (saveAdmins()) {
        showSuccess("Admin " + username + " added.");
    }
    pauseScreen();
}

// Admin option: table of all admin accounts (without passwords).
void listAdmins() {
    printHeader("Admin Accounts");
    printTableHeading("  No.  Username              Full Name");
    for (int i = 0; i < adminCount; i++) {
        cout << "  " << left << setw(5) << i + 1 << setw(22) << adminUser[i] << adminName[i] << endl;
    }
    pauseScreen();
}


// ============================================================================
// SECTION 17 : ADMIN PANEL
// ============================================================================

// Menu: everything about members.
void memberManagementMenu() {
    while (true) {
        printHeader("Member Management");
        printMenuOption(1, "Register New Member");
        printMenuOption(2, "View All Members");
        printMenuOption(3, "Search Members");
        printMenuOption(4, "View Member Details (by ID)");
        printMenuOption(5, "Edit Member");
        printMenuOption(6, "Delete Member");
        printMenuOption(0, "Back");
        switch (readMenuChoice(6)) {
            case 1: registerMember(); break;
            case 2: listAllMembers(); break;
            case 3: searchMembers(); break;
            case 4: viewMemberById(); break;
            case 5: editMember(); break;
            case 6: deleteMember(); break;
            case 0: return;
        }
    }
}

// Asks for a member ID and opens the renewal screen for that member.
void adminRenewMember() {
    printHeader("Renew / Change a Member's Plan");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex != -1) {
        renewMembership(memberIndex, true);
    }
}

// Menu: everything about membership plans.
void plansMenu() {
    while (true) {
        printHeader("Membership Plans");
        printMenuOption(1, "View Plans and Features");
        printMenuOption(2, "Change Plan Price");
        printMenuOption(3, "Edit Plan Features");
        printMenuOption(4, "Add New Plan");
        printMenuOption(5, "Renew / Change a Member's Plan");
        printMenuOption(0, "Back");
        switch (readMenuChoice(5)) {
            case 1: showPlansDetailed(); pauseScreen(); break;
            case 2: changePlanPrice(); break;
            case 3: editPlanFeatures(); break;
            case 4: addNewPlan(); break;
            case 5: adminRenewMember(); break;
            case 0: return;
        }
    }
}

// Asks for a member ID and shows all bills of that member.
void adminMemberBills() {
    printHeader("Bills of a Member");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex != -1) {
        printHeader("Bills of " + memName[memberIndex] + " (" + intToStr(memId[memberIndex]) + ")");
        showMemberBills(memId[memberIndex]);
        pauseScreen();
    }
}

// Asks for a bill number and shows that bill.
void adminViewBill() {
    printHeader("View Bill");
    int billIndex = askForBill("Bill number (0 to cancel): ", 0);
    if (billIndex != -1) {
        viewBillWithSaveOption(billIndex);
        pauseScreen();
    }
}

// Asks for a bill number and records its payment.
void adminRecordPayment() {
    printHeader("Record a Payment");
    int billIndex = askForBill("Bill number to pay (0 to cancel): ", 0);
    if (billIndex != -1) {
        payBill(billIndex, true);
    }
}

// Menu: everything about bills and money.
void billingMenu() {
    while (true) {
        applyLateFees();
        printHeader("Billing");
        printMenuOption(1, "View All Bills");
        printMenuOption(2, "View Paid Bills");
        printMenuOption(3, "View Unpaid Bills");
        printMenuOption(4, "View Overdue Bills");
        printMenuOption(5, "Bills of a Member");
        printMenuOption(6, "View / Save a Bill (by bill number)");
        printMenuOption(7, "Record a Payment");
        printMenuOption(8, "Revenue Summary");
        printMenuOption(9, "Change Late Fee  (now " + formatMoney(lateFeeAmount) + ")");
        printMenuOption(0, "Back");
        switch (readMenuChoice(9)) {
            case 1: listBills(1); break;
            case 2: listBills(2); break;
            case 3: listBills(3); break;
            case 4: listBills(4); break;
            case 5: adminMemberBills(); break;
            case 6: adminViewBill(); break;
            case 7: adminRecordPayment(); break;
            case 8: revenueSummary(); break;
            case 9: changeLateFee(); break;
            case 0: return;
        }
    }
}

// Front desk check-in: asks for the member ID.
void adminCheckIn() {
    printHeader("Check In");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex != -1) {
        cout << endl;
        checkIn(memberIndex);
        pauseScreen();
    }
}

// Front desk check-out: asks for the member ID.
void adminCheckOut() {
    printHeader("Check Out");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex != -1) {
        cout << endl;
        checkOut(memberIndex);
        pauseScreen();
    }
}

// Asks for a member ID and shows all visits of that member.
void adminMemberAttendance() {
    printHeader("Attendance History");
    int memberIndex = askForMember("Member ID (0 to cancel): ");
    if (memberIndex != -1) {
        printHeader("Attendance - " + memName[memberIndex] + " (" + intToStr(memId[memberIndex]) + ")");
        showMemberAttendance(memId[memberIndex]);
        pauseScreen();
    }
}

// Menu: everything about gym visits.
void attendanceMenu() {
    while (true) {
        closeOldVisits();
        printHeader("Attendance (Check In / Check Out)");
        showInfo("Members in the gym right now: " + intToStr(countMembersInside()));
        cout << endl;
        printMenuOption(1, "Check In a Member");
        printMenuOption(2, "Check Out a Member");
        printMenuOption(3, "Who Is In The Gym Now");
        printMenuOption(4, "Attendance Log By Date");
        printMenuOption(5, "Attendance History of a Member");
        printMenuOption(0, "Back");
        switch (readMenuChoice(5)) {
            case 1: adminCheckIn(); break;
            case 2: adminCheckOut(); break;
            case 3: showWhoIsInside(); break;
            case 4: attendanceByDate(); break;
            case 5: adminMemberAttendance(); break;
            case 0: return;
        }
    }
}

// Menu: due date reports.
void dueDatesMenu() {
    while (true) {
        applyLateFees();
        printHeader("Due Dates and Alerts");
        printMenuOption(1, "Memberships Ending in the Next 7 Days");
        printMenuOption(2, "Expired Memberships");
        printMenuOption(3, "Overdue Bills (Blocked Members)");
        printMenuOption(4, "All Members Sorted by Due Date");
        printMenuOption(0, "Back");
        switch (readMenuChoice(4)) {
            case 1: membershipsEndingSoon(); break;
            case 2: expiredMemberships(); break;
            case 3: overdueBillsReport(); break;
            case 4: allDueDatesSorted(); break;
            case 0: return;
        }
    }
}

// Menu: admin password and admin accounts.
void adminSettingsMenu(int adminIndex) {
    while (true) {
        printHeader("Admin Settings");
        printMenuOption(1, "Change My Password");
        printMenuOption(2, "Add New Admin");
        printMenuOption(3, "View Admin Accounts");
        printMenuOption(0, "Back");
        switch (readMenuChoice(3)) {
            case 1: changeAdminPassword(adminIndex); break;
            case 2: addAdmin(); break;
            case 3: listAdmins(); break;
            case 0: return;
        }
    }
}

// Prints the welcome line and quick numbers at the top of the admin panel.
void showAdminWelcome(int adminIndex) {
    setColor(COLOR_BRIGHT);
    cout << "  Welcome, " << adminName[adminIndex] << " (" << adminUser[adminIndex] << ")" << endl;
    setColor(COLOR_DIM);
    cout << "  Members: " << memberCount << "   |   In gym now: " << countMembersInside()
         << "   |   Overdue bills: " << countBills("OVERDUE") << endl;
    cout << endl;
    setColor(COLOR_NORMAL);
}

// Main menu of an admin. Runs until the admin logs out.
void adminPanel(int adminIndex) {
    while (true) {
        applyLateFees();
        closeOldVisits();
        printHeader("Admin Panel");
        showAdminWelcome(adminIndex);
        printMenuOption(1, "Dashboard");
        printMenuOption(2, "Member Management");
        printMenuOption(3, "Membership Plans");
        printMenuOption(4, "Billing");
        printMenuOption(5, "Attendance (Check In / Check Out)");
        printMenuOption(6, "Due Dates and Alerts");
        printMenuOption(7, "Admin Settings");
        printMenuOption(0, "Logout");
        switch (readMenuChoice(7)) {
            case 1: showDashboard(); break;
            case 2: memberManagementMenu(); break;
            case 3: plansMenu(); break;
            case 4: billingMenu(); break;
            case 5: attendanceMenu(); break;
            case 6: dueDatesMenu(); break;
            case 7: adminSettingsMenu(adminIndex); break;
            case 0:
                showSuccess("Logged out. Goodbye, " + adminName[adminIndex] + "!");
                pauseScreen();
                return;
        }
    }
}


// ============================================================================
// SECTION 18 : MEMBER PANEL
// ============================================================================

// Member option: shows the member's bills and opens one in detail.
void memberMyBills(int memberIndex) {
    while (true) {
        printHeader("My Bills");
        int count = showMemberBills(memId[memberIndex]);
        if (count == 0) {
            pauseScreen();
            return;
        }
        cout << endl;
        int billIndex = askForBill("Bill number to see full details (0 to go back): ", memId[memberIndex]);
        if (billIndex == -1) {
            return;
        }
        printHeader("Bill #" + intToStr(billNo[billIndex]));
        viewBillWithSaveOption(billIndex);
        pauseScreen();
    }
}

// Member option: shows unpaid bills and pays one of them.
void memberPayBill(int memberIndex) {
    printHeader("Pay a Bill");
    int unpaid = 0;
    printBillHeading();
    for (int i = 0; i < billCount; i++) {
        if (billMember[i] == memId[memberIndex] && billStatus[i] == "UNPAID") {
            printBillRow(i);
            unpaid++;
        }
    }
    if (unpaid == 0) {
        showSuccess("You have no unpaid bills.");
        pauseScreen();
        return;
    }
    cout << endl;
    int billIndex = askForBill("Bill number to pay (0 to cancel): ", memId[memberIndex]);
    if (billIndex == -1) {
        return;
    }
    payBill(billIndex, false);
}

// Member option: checks in if outside, or checks out if inside.
void memberCheckInOut(int memberIndex) {
    printHeader("Check In / Check Out");
    int visit = findOpenVisit(memId[memberIndex]);
    if (visit == -1) {
        showInfo("You are not in the gym right now.");
        cout << endl;
        if (confirmYesNo("Check in now? (Y/N): ")) {
            cout << endl;
            checkIn(memberIndex);
        }
    } else {
        showInfo("You checked in at " + attIn[visit] + ".");
        cout << endl;
        if (confirmYesNo("Check out now? (Y/N): ")) {
            cout << endl;
            checkOut(memberIndex);
        }
    }
    pauseScreen();
}

// Member option: changes the member's own password.
void memberChangePassword(int memberIndex) {
    printHeader("Change Password");
    string newPassword = readChangedPassword(memPass[memberIndex]);
    if (newPassword == "") {
        return;
    }
    memPass[memberIndex] = newPassword;
    if (saveMembers()) {
        showSuccess("Password changed. Use the new password next time you log in.");
    }
    pauseScreen();
}

// Member option: shows the member's own personal details.
void memberMyProfile(int memberIndex) {
    printHeader("My Profile");
    showPersonalDetails(memberIndex);
    showInfo("To change your details please visit the front desk.");
    pauseScreen();
}

// Member option: shows the membership and what the plan includes.
void memberMyMembership(int memberIndex) {
    printHeader("My Membership");
    showMemberProfile(memberIndex);
    pauseScreen();
}

// Member option: shows all visits of the member.
void memberMyAttendance(int memberIndex) {
    printHeader("My Attendance History");
    showMemberAttendance(memId[memberIndex]);
    pauseScreen();
}

// Reminds the member about an unpaid or overdue bill.
void showBillReminder(int memberIndex) {
    int unpaid = findUnpaidBill(memId[memberIndex]);
    if (unpaid == -1) {
        return;
    }
    string billText = "Bill #" + intToStr(billNo[unpaid]) + " of " + formatMoney(billTotal[unpaid]);
    if (isBillOverdue(unpaid)) {
        showError(billText + " is overdue. Check-in is blocked until it is paid.");
    } else {
        showWarning(billText + " is due on " + prettyDate(billDue[unpaid]) + ".");
    }
}

// Prints name, plan, due date, status and reminders at the top of the panel.
void showMemberWelcome(int memberIndex) {
    setColor(COLOR_BRIGHT);
    cout << "  Welcome, " << memName[memberIndex] << "  (Member ID " << memId[memberIndex] << ")"
         << endl;
    setColor(COLOR_DIM);
    cout << "  Plan: " << getPlanName(memPlan[memberIndex]) << "   |   Due date: "
         << prettyDate(memExpiry[memberIndex]) << " (" << daysLeftText(memExpiry[memberIndex])
         << ")   |   ";
    printStatus(getMemberStatus(memberIndex), 8);
    cout << endl;
    int openVisit = findOpenVisit(memId[memberIndex]);
    if (openVisit != -1) {
        showSuccess("You are checked in since " + attIn[openVisit] + ".");
    }
    showBillReminder(memberIndex);
    cout << endl;
}

// Prints the options of the member panel. Option 6 changes with the situation.
void showMemberOptions(int memberIndex) {
    printMenuOption(1, "My Profile");
    printMenuOption(2, "My Membership and What Is Included");
    printMenuOption(3, "My Bills");
    printMenuOption(4, "Pay a Bill");
    printMenuOption(5, "Renew / Change Plan");
    if (findOpenVisit(memId[memberIndex]) == -1) {
        printMenuOption(6, "Check In");
    } else {
        printMenuOption(6, "Check Out");
    }
    printMenuOption(7, "My Attendance History");
    printMenuOption(8, "Change Password");
    printMenuOption(9, "View All Plans");
    printMenuOption(0, "Logout");
}

// Main menu of a member. Runs until the member logs out.
void memberPanel(int memberIndex) {
    while (true) {
        applyLateFees();
        closeOldVisits();
        printHeader("Member Panel");
        showMemberWelcome(memberIndex);
        showMemberOptions(memberIndex);
        switch (readMenuChoice(9)) {
            case 1: memberMyProfile(memberIndex); break;
            case 2: memberMyMembership(memberIndex); break;
            case 3: memberMyBills(memberIndex); break;
            case 4: memberPayBill(memberIndex); break;
            case 5: renewMembership(memberIndex, false); break;
            case 6: memberCheckInOut(memberIndex); break;
            case 7: memberMyAttendance(memberIndex); break;
            case 8: memberChangePassword(memberIndex); break;
            case 9: showPlansDetailed(); pauseScreen(); break;
            case 0:
                showSuccess("Logged out. See you at the gym, " + memName[memberIndex] + "!");
                pauseScreen();
                return;
        }
    }
}


// ============================================================================
// SECTION 19 : LOGIN SCREENS AND MAIN MENU
// ============================================================================

// Admin login screen. Allows 3 attempts.
void adminLogin() {
    for (int attempt = 1; attempt <= 3; attempt++) {
        printHeader("Admin Login");
        if (attempt > 1) {
            showWarning("Attempt " + intToStr(attempt) + " of 3");
            cout << endl;
        }
        string username = readLine("Username (0 to go back): ");
        if (username == "0") {
            return;
        }
        string password = readLine("Password                : ");
        int adminIndex = findAdminIndex(username);
        if (adminIndex != -1 && adminPass[adminIndex] == password) {
            showSuccess("Login successful.");
            pauseScreen();
            adminPanel(adminIndex);
            return;
        }
        showError("Wrong username or password.");
        pauseScreen();
    }
    printHeader("Admin Login");
    showError("Too many wrong attempts. Returning to the main menu.");
    pauseScreen();
}

// Finds a member by ID (only digits) or by email. Returns the index or -1.
int findMemberByLogin(string login) {
    if (isAllDigits(login)) {
        return findMemberIndex(strToInt(login));
    }
    return findMemberByEmail(login, -1);
}

// Member login screen. Allows 3 attempts.
void memberLogin() {
    for (int attempt = 1; attempt <= 3; attempt++) {
        printHeader("Member Login");
        if (attempt > 1) {
            showWarning("Attempt " + intToStr(attempt) + " of 3");
            cout << endl;
        }
        string login = readLine("Member ID or Email (0 to go back): ");
        if (login == "0") {
            return;
        }
        string password = readLine("Password                         : ");
        int memberIndex = findMemberByLogin(login);
        if (memberIndex != -1 && memPass[memberIndex] == password) {
            showSuccess("Login successful.");
            pauseScreen();
            memberPanel(memberIndex);
            return;
        }
        showError("Wrong member ID / email or password.");
        pauseScreen();
    }
    printHeader("Member Login");
    showError("Too many wrong attempts. Returning to the main menu.");
    pauseScreen();
}

// Shows gym address, timings and plan prices.
void showAbout() {
    printHeader("About Vytron Fitness");
    printLabel("Address", "Plot 21, Main Boulevard, Gulberg III, Lahore");
    printLabel("Phone", "042-35770011");
    printLabel("Timings", "Mon - Sat: 6:00 AM to 11:00 PM");
    printLabel("", "Sunday: 8:00 AM to 2:00 PM");
    cout << endl;
    printSubTitle("Our plans (per month)");
    for (int i = 0; i < planCount; i++) {
        cout << "  " << left << setw(12) << planName[i] << right << setw(12)
             << formatMoney(planPrice[i]) << left << endl;
    }
    cout << endl;
    showInfo("Save up to 15% with longer memberships.");
    showInfo("New members register at the front desk with their CNIC.");
    pauseScreen();
}

// First menu of the program. Runs until the user chooses Exit.
void mainMenu() {
    while (true) {
        printHeader("Main Menu");
        setColor(COLOR_DIM);
        printCentered("Welcome! Please choose how you want to log in.");
        setColor(COLOR_NORMAL);
        cout << endl;
        printMenuOption(1, "Admin Login");
        printMenuOption(2, "Member Login");
        printMenuOption(3, "About Vytron Fitness");
        printMenuOption(0, "Exit");
        switch (readMenuChoice(3)) {
            case 1: adminLogin(); break;
            case 2: memberLogin(); break;
            case 3: showAbout(); break;
            case 0:
                printHeader("Goodbye");
                showSuccess("All data is saved in the \"data\" folder.");
                showSuccess("Thank you for using Vytron Fitness. Stay strong!");
                cout << endl;
                return;
        }
    }
}


// ============================================================================
// SECTION 20 : MAIN
// ============================================================================

// The program starts here: load the files, update late fees and old visits, open the menu.
int main() {
    SetConsoleTitleA("Vytron Fitness - Gym Membership Manager");
    setColor(COLOR_NORMAL);
    loadAllData();
    if (loadProblems > 0) {
        showWarning("Some lines in the data files could not be read and were skipped.");
        pauseScreen();
    }
    if (memberCount == 0) {
        showInfo("No members found in data/members.txt. Starting with an empty gym.");
        showInfo("If you expected sample data, make sure the \"data\" folder is next to the program.");
        pauseScreen();
    }
    applyLateFees();
    closeOldVisits();
    mainMenu();
    setColor(COLOR_NORMAL);
    return 0;
}
