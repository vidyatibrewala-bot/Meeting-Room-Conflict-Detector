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
class Room {
private:
    char name[40];
    Booking bookings[MAX_BOOKINGS]; // Array of Booking objects
    int count;

    void copyName(const char* src) {
        int i = 0;
        while (src[i] != '\0' && i < 39) {
            name[i] = src[i];
            i++;
        }
        name[i] = '\0';
    }

    bool sameName(const char* a, const char* b) const {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (a[i] != b[i]) {
                return false;
            }
            i++;
        }
        return a[i] == b[i];
    }

    void sortBookings() {
        for (int i = 1; i < count; i++) {
            Booking temp = bookings[i];
            int j = i - 1;
            while (j >= 0 && temp < bookings[j]) { // Uses overloaded '<'
                bookings[j + 1] = bookings[j];
                j--;
            }
            bookings[j + 1] = temp;
        }
    }

    bool hasConflict(const Booking& candidate, int skipIndex) const {
        for (int i = 0; i < count; i++) {
            if (i == skipIndex) {
                continue;
            }
            if (bookings[i] == candidate) { // Uses overloaded '=='
                return true;
            }
        }
        return false;
    }

public:
    Room() {
        name[0] = '\0';
        count = 0;
    }

    Room(const char* roomName) {
        if (roomName == 0 || roomName[0] == '\0') {
            throw "Invalid room: room name cannot be empty.";
        }
        copyName(roomName);
        count = 0;
    }

    const char* getName() const {
        return name;
    }

    bool isNamed(const char* target) const {
        return sameName(name, target);
    }

    void addBooking(const Booking& b) {
        if (count >= MAX_BOOKINGS) {
            throw "Room booking limit reached.";
        }
        if (hasConflict(b, -1)) {
            throw "Booking conflict detected in room.";
        }
        bookings[count] = b;
        count++;
        sortBookings();
    }

    void extendBooking(const char* meetingTitle, int extraMinutes) {
        int index = -1;
        for (int i = 0; i < count; i++) {
            if (bookings[i].matchesTitle(meetingTitle)) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            throw "Meeting not found in room.";
        }

        Booking updated = bookings[index];
        updated += extraMinutes; // Uses overloaded '+='

        if (hasConflict(updated, index)) {
            throw "Extension conflict: extended time overlaps another meeting.";
        }

        bookings[index] = updated;
        sortBookings();
    }

    void printTimetable() const {
        std::cout << "Room: " << name << "\n";
        std::cout << "------------------------\n";
        if (count == 0) {
            std::cout << "  No bookings.\n";
        } else {
            for (int i = 0; i < count; i++) {
                bookings[i].display();
            }
        }
        std::cout << "\n";
    }
};

class BookingDesk {
private:
    Room rooms[MAX_ROOMS]; // Array of Room objects
    int roomCount;

    int findRoom(const char* roomName) const {
        for (int i = 0; i < roomCount; i++) {
            if (rooms[i].isNamed(roomName)) {
                return i;
            }
        }
        return -1;
    }

public:
    BookingDesk() {
        roomCount = 0;
    }

    void addRoom(const char* roomName) {
        if (roomCount >= MAX_ROOMS) {
            throw "Maximum room limit reached.";
        }
        if (findRoom(roomName) != -1) {
            throw "Duplicate room name.";
        }
        rooms[roomCount] = Room(roomName);
        roomCount++;
    }

    void book(const char* roomName, const char* title, int sh, int sm, int eh, int em) {
        int idx = findRoom(roomName);
        if (idx == -1) {
            throw "Room not found.";
        }
        Booking b(title, sh, sm, eh, em);
        rooms[idx].addBooking(b);
    }

    void extend(const char* roomName, const char* title, int extraMinutes) {
        int idx = findRoom(roomName);
        if (idx == -1) {
            throw "Room not found.";
        }
        rooms[idx].extendBooking(title, extraMinutes);
    }

    void printFinalTimetable() const {
        std::cout << "=== FINAL TIMETABLE ===\n\n";
        for (int i = 0; i < roomCount; i++) {
            rooms[i].printTimetable();
        }
    }
};

int main() {
    BookingDesk desk;

    try {
        desk.addRoom("Conference Hall");
        desk.addRoom("Meeting Room 1");
    } catch (const char* msg) {
        std::cout << "Error: " << msg << "\n";
    }

    try {
        desk.book("Conference Hall", "Design Review", 11, 0, 12, 0);
        desk.book("Conference Hall", "Daily Standup", 9, 0, 9, 30);
        desk.book("Conference Hall", "Sprint Planning", 12, 0, 13, 0);
    } catch (const char* msg) {
        std::cout << "Booking Error: " << msg << "\n";
    }

    // Invalid time exception
    try {
        desk.book("Conference Hall", "Bad Slot", 15, 0, 14, 0);
    } catch (const char* msg) {
        std::cout << "Booking Error: " << msg << "\n";
    }

    // Overlapping booking exception ('==')
    try {
        desk.book("Conference Hall", "Overlap Sync", 11, 30, 12, 15);
    } catch (const char* msg) {
        std::cout << "Booking Error: " << msg << "\n";
    }

    // Extend booking using '+='
    try {
        desk.extend("Conference Hall", "Daily Standup", 30);
    } catch (const char* msg) {
        std::cout << "Extend Error: " << msg << "\n";
    }

    // Conflicting extension using '+='
    try {
        desk.extend("Conference Hall", "Design Review", 30);
    } catch (const char* msg) {
        std::cout << "Extend Error: " << msg << "\n";
    }

    desk.printFinalTimetable();
    return 0;
}
