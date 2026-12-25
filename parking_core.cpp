// Part 1: Parking data and business logic
// Owner: M. Muazzam Sharif (260201051)
#include "parkwise.h"

Vehicle parking[TOTAL_SLOTS];
Screen currentScreen = DASHBOARD;
char vehicleNumber[TEXT_SIZE] = "";
char vehicleType[TEXT_SIZE] = "Car";
char message[100] = "Welcome! Select an option.";
int selectedType = 0;

void SetMessage(const char* text) {
    strcpy(message, text);
}

void ClearInput() {
    vehicleNumber[0] = '\0';
}

void InitializeParking(Vehicle* slots) {
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        slots[i].number[0] = '\0';
        slots[i].type[0] = '\0';
        slots[i].entryTime = 0;
        slots[i].occupied = false;
    }
}

void SaveRecords(const Vehicle* slots) {
    ofstream file("parking_records.txt");
    if (!file) {
        SetMessage("Error: Could not save records.");
        return;
    }

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (slots[i].occupied) {
            file << slots[i].number << '\n';
            file << slots[i].type << '\n';
            file << static_cast<long long>(slots[i].entryTime) << '\n';
        }
    }
    file.close();
}

void LoadRecords(Vehicle* slots) {
    ifstream file("parking_records.txt");
    if (!file) return;

    string number, type;
    long long entry;
    int index = 0;

    while (index < TOTAL_SLOTS && getline(file, number)) {
        if (!getline(file, type)) break;
        if (!(file >> entry)) break;
        file.ignore(1000, '\n');

        if (number.length() < TEXT_SIZE && type.length() < TEXT_SIZE) {
            strcpy(slots[index].number, number.c_str());
            strcpy(slots[index].type, type.c_str());
            slots[index].entryTime = static_cast<time_t>(entry);
            slots[index].occupied = true;
            index++;
        }
    }
    file.close();
}

int FindVehicle(const Vehicle* slots, const char* number) {
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (slots[i].occupied && strcmp(slots[i].number, number) == 0) {
            return i;
        }
    }
    return -1;
}

int FindEmptySlot(const Vehicle* slots) {
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (!slots[i].occupied) return i;
    }
    return -1;
}

int CountOccupied(const Vehicle* slots) {
    int count = 0;
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (slots[i].occupied) count++;
    }
    return count;
}

double CalculateFee(time_t entryTime) {
    time_t now = time(nullptr);
    double seconds = difftime(now, entryTime);
    if (seconds < 0) seconds = 0;

    // Minimum charge is one hour; every started hour is charged.
    int hours = static_cast<int>(seconds / 3600.0);
    if (seconds > hours * 3600.0) hours++;
    if (hours < 1) hours = 1;

    return hours * HOURLY_RATE;
}

void RegisterVehicle(Vehicle* slots) {
    if (strlen(vehicleNumber) == 0) {
        SetMessage("Please enter a vehicle registration number.");
        return;
    }

    for (int i = 0; vehicleNumber[i] != '\0'; i++) {
        if (vehicleNumber[i] == ' ') {
            SetMessage("Registration number cannot contain spaces.");
            return;
        }
    }

    if (FindVehicle(slots, vehicleNumber) != -1) {
        SetMessage("This vehicle is already parked.");
        return;
    }

    int index = FindEmptySlot(slots);
    if (index == -1) {
        SetMessage("Parking is full. No slot is available.");
        return;
    }

    strcpy(slots[index].number, vehicleNumber);
    strcpy(slots[index].type, vehicleType);
    slots[index].entryTime = time(nullptr);
    slots[index].occupied = true;

    SaveRecords(slots);
    SetMessage("Vehicle registered successfully!");
    ClearInput();
}

void RemoveVehicle(Vehicle* slots) {
    if (strlen(vehicleNumber) == 0) {
        SetMessage("Enter the vehicle number first.");
        return;
    }

    int index = FindVehicle(slots, vehicleNumber);
    if (index == -1) {
        SetMessage("Vehicle not found in the parking area.");
        return;
    }

    double fee = CalculateFee(slots[index].entryTime);
    char result[100];
    snprintf(result, sizeof(result), "Vehicle removed. Parking fee: Rs. %.0f", fee);

    slots[index].occupied = false;
    slots[index].number[0] = '\0';
    slots[index].type[0] = '\0';
    slots[index].entryTime = 0;

    SaveRecords(slots);
    SetMessage(result);
    ClearInput();
}

void SearchVehicle(const Vehicle* slots) {
    if (strlen(vehicleNumber) == 0) {
        SetMessage("Enter a registration number to search.");
        return;
    }

    int index = FindVehicle(slots, vehicleNumber);
    if (index == -1) {
        SetMessage("Vehicle not found.");
    } else {
        char result[100];
        snprintf(result, sizeof(result), "Found: %s | Type: %s | Slot: %d",
                 slots[index].number, slots[index].type, index + 1);
        SetMessage(result);
    }
}

string FormatTime(time_t value) {
    char buffer[30];
    tm* timeInfo = localtime(&value);
    if (timeInfo == nullptr) return "Unknown";
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %I:%M %p", timeInfo);
    return string(buffer);
}
