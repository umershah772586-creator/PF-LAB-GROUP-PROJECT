// Part 2: Raylib GUI drawing functions
// Owner: Jamshaid Bashir (260201067)
#include "parkwise.h"

const int WINDOW_W = 1180;
const int WINDOW_H = 760;
const Color BG = {13, 20, 32, 255};
const Color PANEL = {23, 34, 51, 255};
const Color PANEL_LIGHT = {31, 45, 65, 255};
const Color TEXT_MAIN = {239, 244, 250, 255};
const Color TEXT_MUTED = {157, 173, 192, 255};
const Color ACCENT = {62, 151, 224, 255};
const Color SLOT_GREEN = {55, 174, 125, 255};
const Color SLOT_RED = {211, 91, 87, 255};

void DrawLabel(const char* value, int x, int y, int size, Color color) {
    DrawText(value, x, y, size, color);
}

void DrawButton(Rectangle area, const char* label, bool active) {
    Color fill = active ? ACCENT : PANEL_LIGHT;
    if (CheckCollisionPointRec(GetMousePosition(), area)) fill = active ? Color{82, 169, 238, 255} : Color{47, 66, 91, 255};
    DrawRectangleRounded(area, 0.20f, 8, fill);
    int fontSize = 18;
    int width = MeasureText(label, fontSize);
    DrawText(label, (int)(area.x + (area.width - width) / 2), (int)(area.y + (area.height - fontSize) / 2), fontSize, TEXT_MAIN);
}

bool ButtonClicked(Rectangle area) {
    return CheckCollisionPointRec(GetMousePosition(), area) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void DrawPanel(Rectangle area) {
    DrawRectangleRounded(area, 0.12f, 10, PANEL);
}

void DrawInputBox(Rectangle area, const char* caption, const char* value, bool focused) {
    DrawLabel(caption, (int)area.x, (int)area.y - 28, 16, TEXT_MUTED);
    DrawRectangleRounded(area, 0.12f, 8, Color{16, 26, 40, 255});
    DrawRectangleLinesEx(area, 2, focused ? ACCENT : Color{57, 76, 99, 255});
    DrawText(value, (int)area.x + 14, (int)area.y + 14, 20, TEXT_MAIN);
    if (focused && ((int)(GetTime() * 2) % 2 == 0)) {
        int textWidth = MeasureText(value, 20);
        DrawLine((int)area.x + 15 + textWidth, (int)area.y + 12, (int)area.x + 15 + textWidth, (int)area.y + 36, ACCENT);
    }
}

void DrawSidebar() {
    DrawRectangle(0, 0, 245, WINDOW_H, Color{17, 27, 42, 255});
    DrawCircle(42, 43, 19, ACCENT);
    DrawText("P", 35, 30, 27, RAYWHITE);
    DrawText("PARKWISE", 73, 29, 21, TEXT_MAIN);
    DrawText("PARKING CONTROL", 74, 54, 10, TEXT_MUTED);
    DrawLine(24, 91, 220, 91, Color{49, 65, 84, 255});

    DrawText("MAIN MENU", 27, 116, 12, TEXT_MUTED);
    const char* names[5] = {"Dashboard", "Vehicle Entry", "Vehicle Exit", "Search Vehicle", "Parking Records"};
    Screen screens[5] = {DASHBOARD, ENTRY_SCREEN, EXIT_SCREEN, SEARCH_SCREEN, RECORDS_SCREEN};
    for (int i = 0; i < 5; i++) {
        Rectangle item = {20, (float)(145 + i * 58), 205, 46};
        bool selected = currentScreen == screens[i];
        if (selected) DrawRectangleRounded(item, 0.18f, 8, Color{36, 75, 112, 255});
        if (CheckCollisionPointRec(GetMousePosition(), item) && !selected) DrawRectangleRounded(item, 0.18f, 8, Color{30, 45, 64, 255});
        DrawCircle((int)item.x + 18, (int)item.y + 23, 4, selected ? Color{120, 202, 255, 255} : TEXT_MUTED);
        DrawText(names[i], (int)item.x + 34, (int)item.y + 13, 16, selected ? TEXT_MAIN : TEXT_MUTED);
    }

    DrawLine(24, 456, 220, 456, Color{49, 65, 84, 255});
    Rectangle help = {20, 476, 205, 46};
    bool helpSelected = currentScreen == HELP_SCREEN;
    if (helpSelected || CheckCollisionPointRec(GetMousePosition(), help)) DrawRectangleRounded(help, 0.18f, 8, Color{30, 45, 64, 255});
    DrawText("Help & Instructions", 54, 490, 15, helpSelected ? TEXT_MAIN : TEXT_MUTED);
    DrawText("PF SEMESTER PROJECT", 27, 696, 11, TEXT_MUTED);
    DrawText("C++  |  RAYLIB", 27, 714, 11, Color{105, 160, 205, 255});
}

void DrawTopBar(const char* title, const char* subtitle) {
    DrawText(title, 280, 34, 29, TEXT_MAIN);
    DrawText(subtitle, 282, 72, 15, TEXT_MUTED);
    DrawLine(280, 105, 1145, 105, Color{43, 58, 78, 255});
    DrawCircle(1100, 49, 17, PANEL_LIGHT);
    DrawText("A", 1094, 39, 19, TEXT_MAIN);
    DrawText("ADMIN", 1125, 42, 12, TEXT_MUTED);
}

void DrawStatCard(Rectangle area, const char* heading, const char* value, const char* note, Color accent) {
    DrawPanel(area);
    DrawRectangleRounded({area.x + 17, area.y + 18, 5, area.height - 36}, 0.5f, 5, accent);
    DrawText(heading, (int)area.x + 36, (int)area.y + 18, 15, TEXT_MUTED);
    DrawText(value, (int)area.x + 36, (int)area.y + 45, 34, TEXT_MAIN);
    DrawText(note, (int)area.x + 36, (int)area.y + 88, 12, TEXT_MUTED);
}

void DrawDashboard(const Vehicle* slots) {
    DrawTopBar("Parking dashboard", "Overview of parking activity and available spaces");
    int occupied = CountOccupied(slots);
    DrawStatCard({280, 128, 265, 125}, "TOTAL PARKING SLOTS", "20", "Parking capacity", ACCENT);
    DrawStatCard({565, 128, 265, 125}, "OCCUPIED SLOTS", TextFormat("%02d", occupied), "Currently parked vehicles", SLOT_RED);
    DrawStatCard({850, 128, 295, 125}, "AVAILABLE SLOTS", TextFormat("%02d", TOTAL_SLOTS - occupied), "Ready for new vehicles", SLOT_GREEN);

    DrawPanel({280, 275, 865, 420});
    DrawText("Parking slot overview", 305, 298, 20, TEXT_MAIN);
    DrawText("Green: Available     Red: Occupied", 305, 329, 13, TEXT_MUTED);

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        int col = i % 5;
        int row = i / 5;
        int x = 310 + col * 160;
        int y = 375 + row * 72;
        Color slotColor = slots[i].occupied ? Color{91, 48, 53, 255} : Color{31, 91, 73, 255};
        Color borderColor = slots[i].occupied ? SLOT_RED : SLOT_GREEN;
        Rectangle tile = {(float)x, (float)y, 137, 55};
        DrawRectangleRounded(tile, 0.16f, 8, slotColor);
        DrawRectangleLinesEx(tile, 1, borderColor);
        DrawText(TextFormat("SLOT %02d", i + 1), x + 12, y + 9, 14, TEXT_MAIN);
        DrawText(slots[i].occupied ? slots[i].number : "AVAILABLE", x + 12, y + 31, 11, slots[i].occupied ? Color{255, 190, 170, 255} : Color{151, 225, 188, 255});
    }
}

void DrawFormScreen(const char* title, const char* subtitle, const char* action, int mode) {
    DrawTopBar(title, subtitle);
    DrawPanel({300, 145, 820, 520});
    DrawText("VEHICLE DETAILS", 340, 180, 18, TEXT_MAIN);
    DrawText("Enter the registration number to continue.", 340, 210, 14, TEXT_MUTED);
    DrawInputBox({340, 275, 500, 58}, "REGISTRATION NUMBER", vehicleNumber, true);

    if (mode == 1) {
        DrawText("VEHICLE TYPE", 340, 370, 15, TEXT_MUTED);
        DrawButton({340, 405, 145, 48}, "Car", selectedType == 0);
        DrawButton({500, 405, 145, 48}, "Bike", selectedType == 1);
        DrawButton({660, 405, 145, 48}, "Van", selectedType == 2);
    }

    DrawButton({340, 500, 220, 52}, action, true);
    DrawText(message, 340, 580, 15, (strstr(message, "success") || strstr(message, "Found") || strstr(message, "fee")) ? SLOT_GREEN : Color{238, 185, 112, 255});
    DrawText("Tip: Use Backspace to correct the registration number.", 340, 615, 12, TEXT_MUTED);
}

void DrawRecords(const Vehicle* slots) {
    DrawTopBar("Parking records", "Vehicles currently inside the parking area");
    DrawPanel({280, 128, 865, 565});
    DrawText("SLOT", 305, 155, 13, TEXT_MUTED);
    DrawText("REGISTRATION NUMBER", 390, 155, 13, TEXT_MUTED);
    DrawText("TYPE", 650, 155, 13, TEXT_MUTED);
    DrawText("ENTRY DATE / TIME", 755, 155, 13, TEXT_MUTED);
    DrawText("EST. FEE", 1010, 155, 13, TEXT_MUTED);
    DrawLine(302, 182, 1120, 182, Color{57, 73, 94, 255});

    int row = 0;
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (slots[i].occupied) {
            int y = 195 + row * 23;
            DrawText(TextFormat("%02d", i + 1), 310, y, 12, TEXT_MAIN);
            DrawText(TextFormat("%.18s", slots[i].number), 390, y, 12, TEXT_MAIN);
            DrawText(slots[i].type, 650, y, 12, TEXT_MUTED);
            DrawText(FormatTime(slots[i].entryTime).c_str(), 755, y, 11, TEXT_MUTED);
            DrawText(TextFormat("Rs. %.0f", CalculateFee(slots[i].entryTime)), 1010, y, 12, SLOT_GREEN);
            DrawLine(305, y + 19, 1120, y + 19, Color{39, 53, 72, 255});
            row++;
        }
    }
    if (row == 0) DrawText("No vehicles are currently parked.", 310, 215, 18, TEXT_MUTED);
    DrawText(TextFormat("%d vehicle(s) currently parked", row), 310, 650, 13, TEXT_MUTED);
}

void DrawHelp() {
    DrawTopBar("Help & instructions", "Quick guide to operating the parking system");
    DrawPanel({280, 140, 865, 540});
    const char* lines[6] = {
        "1. Vehicle Entry: Open Vehicle Entry, type a registration number and choose a vehicle type.",
        "2. Vehicle Exit: Enter the parked vehicle number to remove it and calculate its fee.",
        "3. Search Vehicle: Find a currently parked vehicle using its registration number.",
        "4. Parking Records: View vehicle numbers, types, entry times and estimated fees.",
        "5. Automatic Saving: Current parking records are saved in parking_records.txt.",
        "6. Parking Capacity: The system supports up to 20 vehicles at one time."
    };
    DrawText("HOW TO USE PARKWISE", 320, 180, 20, TEXT_MAIN);
    for (int i = 0; i < 6; i++) DrawText(lines[i], 320, 235 + i * 48, 15, TEXT_MUTED);
    DrawRectangleRounded({320, 560, 760, 65}, 0.12f, 8, Color{38, 57, 76, 255});
    DrawText("FEE POLICY", 340, 573, 13, Color{130, 194, 235, 255});
    DrawText("Rs. 50 per started hour, with a minimum charge of one hour.", 340, 594, 15, TEXT_MAIN);
}
