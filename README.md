# Meeting Room Conflict Detector

| Field | Details |
| --- | --- |
| **Student Name** | Vidya Tibrewala |
| **Roll Number** | 25EACAD112 |
| **Language** | C++ |

---

## 1. Problem Overview

The **Meeting Room Conflict Detector** manages meeting bookings across corporate rooms, validates booking times, detects overlapping schedules using operator overloading, sorts timetables chronologically, extends meetings safely, and handles invalid inputs or conflicts through exceptions.

---

## 2. Core OOP Concepts Used

* **Classes & Objects:** Implemented via `Booking`, `Room`, and `BookingDesk` classes.
* **Constructors:** Default and parameterized constructors initialize objects and validate input data.
* **Array of Objects:** `Room` stores an array of `Booking` objects, and `BookingDesk` stores an array of `Room` objects.
* **Operator Overloading:**
* `==` : Detects overlapping time slots between two bookings.
* `<` : Orders bookings chronologically by start time (and end time on ties).
* `+=` : Extends a booking's end time by a given number of minutes.


* **Exception Handling:** Uses `try`, `throw`, and `catch` for invalid times, overlapping bookings, extension conflicts, and missing rooms/meetings.

---

## 3. Class Structure

* **`Booking`**: Stores meeting title, start time, and end time (in minutes from `00:00`), and overloads `==`, `<`, and `+=`.
* **`Room`**: Manages an array of `Booking` objects, checks conflicts, sorts bookings, handles extensions, and prints the room timetable.
* **`BookingDesk`**: Manages an array of `Room` objects and coordinates room registration, booking, extending, and final timetable output.

---

## 4. Compilation & Execution

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o conflict_detector
./conflict_detector

```

---

## 5. Sample Output

```text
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

```
