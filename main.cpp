// Part 3: Application control, input and navigation
// Owner: Umer Ali (260201082)
#include "parkwise.h"

void HandleSidebarClicks() {
    Screen screens[5] = {DASHBOARD, ENTRY_SCREEN, EXIT_SCREEN, SEARCH_SCREEN, RECORDS_SCREEN};
    for (int i = 0; i < 5; i++) {
        Rectangle item = {20, (float)(145 + i * 58), 205, 46};
        if (ButtonClicked(item)) {
            currentScreen = screens[i];
            ClearInput();
            if (currentScreen == ENTRY_SCREEN) SetMessage("Enter vehicle details.");
            else if (currentScreen == EXIT_SCREEN) SetMessage("Enter the vehicle number to exit.");
            else if (currentScreen == SEARCH_SCREEN) SetMessage("Enter a vehicle number to search.");
        }
    }
    if (ButtonClicked({20, 476, 205, 46})) currentScreen = HELP_SCREEN;
}

void ReadNumberInput() {
    int key = GetCharPressed();
    while (key > 0) {
        int length = (int)strlen(vehicleNumber);
        if (length < TEXT_SIZE - 1 && key >= 32 && key <= 126 && key != ' ') {
            vehicleNumber[length] = (char)toupper(key);
            vehicleNumber[length + 1] = '\0';
        }
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE)) {
        int length = (int)strlen(vehicleNumber);
        if (length > 0) vehicleNumber[length - 1] = '\0';
    }
}

int main() {
    InitWindow(WINDOW_W, WINDOW_H, "ParkWise | Parking Management System");
    SetTargetFPS(60);
    InitializeParking(parking);
    LoadRecords(parking);

    while (!WindowShouldClose()) {
        if (currentScreen == ENTRY_SCREEN || currentScreen == EXIT_SCREEN || currentScreen == SEARCH_SCREEN) ReadNumberInput();

        BeginDrawing();
        ClearBackground(BG);
        DrawSidebar();

        if (currentScreen == DASHBOARD) {
            DrawDashboard(parking);
        } else if (currentScreen == ENTRY_SCREEN) {
            DrawFormScreen("Vehicle entry", "Register a new vehicle in the parking area", "Register vehicle", 1);
            if (ButtonClicked({340, 405, 145, 48})) { selectedType = 0; strcpy(vehicleType, "Car"); }
            if (ButtonClicked({500, 405, 145, 48})) { selectedType = 1; strcpy(vehicleType, "Bike"); }
            if (ButtonClicked({660, 405, 145, 48})) { selectedType = 2; strcpy(vehicleType, "Van"); }
            if (ButtonClicked({340, 500, 220, 52})) RegisterVehicle(parking);
        } else if (currentScreen == EXIT_SCREEN) {
            DrawFormScreen("Vehicle exit", "Remove a vehicle and calculate its parking fee", "Process vehicle exit", 0);
            if (ButtonClicked({340, 500, 220, 52})) RemoveVehicle(parking);
        } else if (currentScreen == SEARCH_SCREEN) {
            DrawFormScreen("Search vehicle", "Find a vehicle by its registration number", "Search records", 0);
            if (ButtonClicked({340, 500, 220, 52})) SearchVehicle(parking);
        } else if (currentScreen == RECORDS_SCREEN) {
            DrawRecords(parking);
        } else if (currentScreen == HELP_SCREEN) {
            DrawHelp();
        }

        HandleSidebarClicks();
        EndDrawing();
    }
    SaveRecords(parking);
    CloseWindow();
    return 0;
}
