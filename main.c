/*
 * Parking Lot Management System
 * Demonstrates structures, enumerated types, arrays, and functions in C.
 */

#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10
#define NAME_LENGTH 50
#define NUMBER_LENGTH 20

typedef enum {
    BIKE = 1,
    CAR,
    VAN
} VehicleType;

typedef enum {
    AVAILABLE = 0,
    OCCUPIED = 1
} SlotStatus;

typedef struct {
    int slotNumber;
    SlotStatus status;
    char ownerName[NAME_LENGTH];
    char vehicleNumber[NUMBER_LENGTH];
    VehicleType type;
} ParkingSlot;

ParkingSlot parking[MAX_SLOTS];

const char *getVehicleTypeName(VehicleType type) {
    switch (type) {
        case BIKE: return "Bike";
        case CAR:  return "Car";
        case VAN:  return "Van";
        default:   return "Unknown";
    }
}

int getHourlyRate(VehicleType type) {
    switch (type) {
        case BIKE: return 10;
        case CAR:  return 20;
        case VAN:  return 30;
        default:   return 0;
    }
}

void initializeParking(void) {
    int i;
    for (i = 0; i < MAX_SLOTS; i++) {
        parking[i].slotNumber = i + 1;
        parking[i].status = AVAILABLE;
        strcpy(parking[i].ownerName, "-");
        strcpy(parking[i].vehicleNumber, "-");
        parking[i].type = BIKE;
    }
}

int findVehicle(const char number[]) {
    int i;
    for (i = 0; i < MAX_SLOTS; i++) {
        if (parking[i].status == OCCUPIED &&
            strcmp(parking[i].vehicleNumber, number) == 0) {
            return i;
        }
    }
    return -1;
}

void parkVehicle(void) {
    int i, typeChoice;
    char name[NAME_LENGTH], number[NUMBER_LENGTH];

    for (i = 0; i < MAX_SLOTS; i++) {
        if (parking[i].status == AVAILABLE) break;
    }

    if (i == MAX_SLOTS) {
        printf("\nSorry! The parking lot is full.\n");
        return;
    }

    printf("\nEnter owner name: ");
    scanf(" %49[^\n]", name);

    printf("Enter vehicle number: ");
    scanf(" %19s", number);

    if (findVehicle(number) != -1) {
        printf("\nThis vehicle is already parked.\n");
        return;
    }

    printf("\nVehicle Type\n1. Bike\n2. Car\n3. Van\nEnter choice: ");
    if (scanf("%d", &typeChoice) != 1 || typeChoice < 1 || typeChoice > 3) {
        printf("\nInvalid vehicle type.\n");
        return;
    }

    strcpy(parking[i].ownerName, name);
    strcpy(parking[i].vehicleNumber, number);
    parking[i].type = (VehicleType)typeChoice;
    parking[i].status = OCCUPIED;

    printf("\nVehicle parked successfully!\n");
    printf("Assigned Slot : %d\n", parking[i].slotNumber);
    printf("Vehicle Type  : %s\n", getVehicleTypeName(parking[i].type));
}

void removeVehicle(void) {
    char number[NUMBER_LENGTH];
    int index, hours, fee;

    printf("\nEnter vehicle number to remove: ");
    scanf(" %19s", number);

    index = findVehicle(number);
    if (index == -1) {
        printf("\nVehicle not found in the parking lot.\n");
        return;
    }

    printf("Enter parking duration in hours: ");
    if (scanf("%d", &hours) != 1 || hours < 1) {
        printf("\nInvalid duration. Enter at least 1 hour.\n");
        return;
    }

    fee = hours * getHourlyRate(parking[index].type);

    printf("\n--------- PARKING BILL ---------\n");
    printf("Vehicle Number : %s\n", parking[index].vehicleNumber);
    printf("Vehicle Type   : %s\n", getVehicleTypeName(parking[index].type));
    printf("Duration       : %d hour(s)\n", hours);
    printf("Rate per Hour  : Rs. %d\n", getHourlyRate(parking[index].type));
    printf("Total Amount   : Rs. %d\n", fee);
    printf("--------------------------------\n");

    parking[index].status = AVAILABLE;
    strcpy(parking[index].ownerName, "-");
    strcpy(parking[index].vehicleNumber, "-");
    printf("Vehicle removed. Slot %d is now available.\n", parking[index].slotNumber);
}

void displayParking(void) {
    int i, occupied = 0;

    printf("\n---------------- PARKING STATUS ----------------\n");
    printf("%-8s %-12s %-20s %-15s\n",
           "Slot", "Status", "Vehicle Number", "Type");
    printf("------------------------------------------------\n");

    for (i = 0; i < MAX_SLOTS; i++) {
        if (parking[i].status == OCCUPIED) {
            printf("%-8d %-12s %-20s %-15s\n",
                   parking[i].slotNumber, "Occupied",
                   parking[i].vehicleNumber,
                   getVehicleTypeName(parking[i].type));
            occupied++;
        } else {
            printf("%-8d %-12s %-20s %-15s\n",
                   parking[i].slotNumber, "Available", "-", "-");
        }
    }

    printf("------------------------------------------------\n");
    printf("Total Slots: %d | Occupied: %d | Available: %d\n",
           MAX_SLOTS, occupied, MAX_SLOTS - occupied);
}

void searchVehicle(void) {
    char number[NUMBER_LENGTH];
    int index;

    printf("\nEnter vehicle number to search: ");
    scanf(" %19s", number);

    index = findVehicle(number);
    if (index == -1) {
        printf("\nVehicle not found.\n");
    } else {
        printf("\nVehicle found!\n");
        printf("Owner Name    : %s\n", parking[index].ownerName);
        printf("Vehicle Number: %s\n", parking[index].vehicleNumber);
        printf("Vehicle Type  : %s\n", getVehicleTypeName(parking[index].type));
        printf("Parking Slot  : %d\n", parking[index].slotNumber);
    }
}

void displaySummary(void) {
    int i, bikes = 0, cars = 0, vans = 0, occupied = 0;

    for (i = 0; i < MAX_SLOTS; i++) {
        if (parking[i].status == OCCUPIED) {
            occupied++;
            if (parking[i].type == BIKE) bikes++;
            else if (parking[i].type == CAR) cars++;
            else if (parking[i].type == VAN) vans++;
        }
    }

    printf("\n----------- PARKING SUMMARY -----------\n");
    printf("Total parking slots : %d\n", MAX_SLOTS);
    printf("Occupied slots      : %d\n", occupied);
    printf("Available slots     : %d\n", MAX_SLOTS - occupied);
    printf("Bikes parked        : %d\n", bikes);
    printf("Cars parked         : %d\n", cars);
    printf("Vans parked         : %d\n", vans);
    printf("---------------------------------------\n");
}

int main(void) {
    int choice;

    initializeParking();

    do {
        printf("\n========== PARKING LOT MANAGEMENT SYSTEM ==========\n");
        printf("1. Park a vehicle\n");
        printf("2. Remove a vehicle and generate bill\n");
        printf("3. Display parking status\n");
        printf("4. Search for a vehicle\n");
        printf("5. Display parking summary\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Please restart and enter a number.\n");
            return 1;
        }

        switch (choice) {
            case 1: parkVehicle(); break;
            case 2: removeVehicle(); break;
            case 3: displayParking(); break;
            case 4: searchVehicle(); break;
            case 5: displaySummary(); break;
            case 0: printf("\nThank you for using the Parking Lot Management System!\n"); break;
            default: printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
