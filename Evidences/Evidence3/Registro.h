// Cesar Cardenas - A00844803
#ifndef REGISTRO_H
#define REGISTRO_H

#include <cstdint>
#include <string>

using namespace std;

struct Registro {
    string month;
    int day;
    int year;
    string time;
    string ip;
    string message;

    int monthNumber;
    int seconds;
    uint32_t ipNumber;

    Registro() {
        day = 0;
        year = 0;
        monthNumber = 0;
        seconds = 0;
        ipNumber = 0;
    }
};

inline int getMonthNumber(const string& month) {
    const string months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };

    for (int i = 0; i < 12; i++) {
        if (month == months[i]) return i + 1;
    }

    return 0;
}

inline bool isLeapYear(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

inline int daysInMonth(int month, int year) {
    const int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;

    return days[month - 1];
}

inline bool parseTime(const string& time, int& seconds) {
    if (time.length() != 8 || time[2] != ':' || time[5] != ':') {
        return false;
    }

    for (int i = 0; i < 8; i++) {
        if (i != 2 && i != 5 &&
            (time[i] < '0' || time[i] > '9')) {
            return false;
        }
    }

    int hour = (time[0] - '0') * 10 + time[1] - '0';
    int minute = (time[3] - '0') * 10 + time[4] - '0';
    int second = (time[6] - '0') * 10 + time[7] - '0';

    if (hour > 23 || minute > 59 || second > 59) {
        return false;
    }

    seconds = hour * 3600 + minute * 60 + second;
    return true;
}

inline bool parseIPv4(const string& ip, uint32_t& number) {
    number = 0;
    int parts = 0;
    int value = 0;
    bool hasDigit = false;

    for (size_t i = 0; i <= ip.length(); i++) {
        if (i == ip.length() || ip[i] == '.') {
            if (!hasDigit || value > 255 || parts == 4) {
                return false;
            }

            number = (number << 8) | value;
            parts++;
            value = 0;
            hasDigit = false;
        } else {
            if (ip[i] < '0' || ip[i] > '9') return false;

            hasDigit = true;
            value = value * 10 + ip[i] - '0';
            if (value > 255) return false;
        }
    }

    return parts == 4;
}

inline bool registroLess(const Registro& a, const Registro& b) {
    if (a.ipNumber != b.ipNumber) return a.ipNumber < b.ipNumber;
    if (a.year != b.year) return a.year < b.year;
    if (a.monthNumber != b.monthNumber) {
        return a.monthNumber < b.monthNumber;
    }
    if (a.day != b.day) return a.day < b.day;
    if (a.seconds != b.seconds) return a.seconds < b.seconds;
    return a.message < b.message;
}

struct MaxRegistroPriority {
    bool operator()(const Registro& a, const Registro& b) const {
        return registroLess(b, a);
    }
};

struct MinRegistroPriority {
    bool operator()(const Registro& a, const Registro& b) const {
        return registroLess(a, b);
    }
};

#endif