# Meeting Room Conflict Detector
A C++ console application for corporate meeting room management that validates booking times, detects overlapping schedules, extends existing meetings, sorts timetables chronologically, and reports errors via exceptions.

Features
Time Validation: Rejects out-of-range hours/minutes and bookings where the end time is not later than the start time.

Conflict Detection (==): Checks whether two bookings overlap in time while allowing back-to-back meetings.

Chronological Ordering (<): Sorts confirmed bookings within each room by start time (and end time on ties).

Booking Extension (+=): Extends a meeting's duration by a given number of minutes while enforcing daily limits (24:00) and checking for overlaps.

Exception Handling: Throws and catches errors for invalid times, scheduling conflicts, missing rooms/meetings, and capacity limits.

Timetable Output: Prints confirmed meetings in time order for every registered room.

Classes & Structure
Booking: Stores meeting title, start time, and end time (in minutes from 00:00), and overloads ==, <, and +=.

Room: Holds an array of Booking objects, checks conflicts, sorts bookings, handles extensions, and prints the room's timetable.

BookingDesk: Manages an array of Room objects and coordinates room registration, booking, extending, and timetable display.

How to Compile and Run
Bash
g++ -std=c++11 -Wall -Wextra main.cpp -o conflict_detector
./conflict_detector
Sample Output
Plaintext
Booking Error: Invalid booking: end time must be later than start time.
Booking Error: Booking conflict detected in room.
Extend Error: Extension conflict: extended time overlaps another meeting.
=== FINAL TIMETABLE ===

Room: Conference Hall
------------------------
  09:00 - 10:00 | Daily Standup
  11:00 - 12:00 | Design Review
  12:00 - 13:00 | Sprint Planning

Room: Meeting Room 1
------------------------
  No bookings.
