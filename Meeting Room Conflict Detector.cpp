#include <iostream>

const int MAX_BOOKINGS = 20;
const int MAX_ROOMS = 10;

class Booking {
private:
    char title[50];
    int startTime; // Minutes from 00:00 (e.g., 9:30 -> 570)
    int endTime;

    void copyText(char* dest, const char* src) {
        int i = 0;
        while (src[i] != '\0' && i < 49) {
            dest[i] = src[i];
            i++;
        }
        dest[i] = '\0';
    }
bool sameText(const char* a, const char* b) const {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (a[i] != b[i]) {
                return false;
            }
            i++;
        }
        return a[i] == b[i];
    }

    int toMinutes(int hour, int minute) {
        if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
            throw "Invalid time: hour must be 0-23 and minute must be 0-59.";
        }
        return hour * 60 + minute;
    }

    void printTime(int totalMin) const {
        int h = totalMin / 60;
        int m = totalMin % 60;
        if (h < 10) std::cout << '0';
        std::cout << h << ':';
        if (m < 10) std::cout << '0';
        std::cout << m;
    }

public:
    // Default constructor (needed for array of objects)
    Booking() {
        title[0] = '\0';
        startTime = 0;
        endTime = 0;
    }

    // Parameterized constructor with validation exception
    Booking(const char* meetingTitle, int startH, int startM, int endH, int endM) {
        copyText(title, meetingTitle);
        int s = toMinutes(startH, startM);
        int e = toMinutes(endH, endM);
        if (e <= s) {
            throw "Invalid booking: end time must be later than start time.";
        }
        startTime = s;
        endTime = e;
    }

    const char* getTitle() const {
        return title;
    }

    bool matchesTitle(const char* name) const {
        return sameText(title, name);
    }

    // Overloaded '==' detects overlapping time intervals
    bool operator==(const Booking& other) const {
        return (startTime < other.endTime) && (other.startTime < endTime);
    }

    // Overloaded '<' orders bookings chronologically
    bool operator<(const Booking& other) const {
        if (startTime != other.startTime) {
            return startTime < other.startTime;
        }
        return endTime < other.endTime;
    }
    // Overloaded '+=' extends booking end time by extraMinutes
    Booking& operator+=(int extraMinutes) {
        if (extraMinutes <= 0) {
            throw "Invalid extension: extra minutes must be greater than 0.";
        }
        if (endTime + extraMinutes > 1440) {
            throw "Invalid extension: booking cannot pass 24:00.";
        }
        endTime += extraMinutes;
        return *this;
    }

    void display() const {
        std::cout << "  ";
        printTime(startTime);
        std::cout << " - ";
        printTime(endTime);
        std::cout << " | " << title << "\n";
    }
};
