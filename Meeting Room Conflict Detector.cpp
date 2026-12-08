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