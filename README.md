# Parking Lot Management System in C

A menu-driven mini project that manages a small parking lot using **structures** and **enumerated types (`enum`)** in C.

## Features

- Park a bike, car, or van in the first available slot.
- Prevent the same vehicle number from being parked twice.
- Remove a vehicle and calculate its parking fee.
- Display the status of all 10 parking slots.
- Search for a parked vehicle by vehicle number.
- Display a summary of occupied slots and vehicle types.

## Concepts used

- `struct` to store parking-slot and vehicle details.
- `enum` to represent vehicle types and parking-slot status.
- Arrays to maintain 10 parking slots.
- Functions for each major operation.
- `switch`, loops, and conditional statements.

## Parking fee

| Vehicle type | Fee per hour |
|---|---:|
| Bike | Rs. 10 |
| Car | Rs. 20 |
| Van | Rs. 30 |

The user enters the parking duration in whole hours when removing a vehicle. The fee is calculated as:

`Total fee = Duration in hours × Rate per hour`

## Files

```text
Parking_Lot_Management_System/
├── main.c
├── README.md
└── screenshots/
    ├── 01_menu_and_park.png
    ├── 02_parking_status.png
    ├── 03_search_vehicle.png
    └── 04_bill_and_exit.png
```

## How to compile and run

### GCC (Linux / macOS / MinGW)

```bash
gcc main.c -o parking
./parking
```

On Windows Command Prompt:

```bash
gcc main.c -o parking.exe
parking.exe
```

You can also open `main.c` in Code::Blocks, Dev-C++, or another C IDE and run it.

## Sample test data

- Owner name: Arun
- Vehicle number: TN 38 AB 1234
- Vehicle type: Car
- Parking duration: 3 hours
- Expected fee: Rs. 60

## Limitations

- The program stores parking details in memory. Records are cleared when the program exits.
- Parking duration is entered manually in whole hours; the program does not use a real-time clock.
- The project is designed as a beginner-friendly console application.


## Team Members

- Nikil Rajamurugan - 7376261EC311
- Madhan M R - 7376261EC274
- Sailesh P S - 7376261EC377

