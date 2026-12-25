// Shared declarations for the three project parts.
// All three .cpp files must remain in the same project folder.
#ifndef PARKWISE_H
#define PARKWISE_H

#include "raylib.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <string>
#include <cctype>
using namespace std;

const int TOTAL_SLOTS = 20;
const int TEXT_SIZE = 30;
const float HOURLY_RATE = 50.0f;

struct Vehicle {
    char number[TEXT_SIZE];
    char type[TEXT_SIZE];
    time_t entryTime;
    bool occupied;
};

enum Screen { DASHBOARD, ENTRY_SCREEN, EXIT_SCREEN, SEARCH_SCREEN, RECORDS_SCREEN, HELP_SCREEN };

extern Vehicle parking[TOTAL_SLOTS];
extern Screen currentScreen;
extern char vehicleNumber[TEXT_SIZE];
extern char vehicleType[TEXT_SIZE];
extern char message[100];
extern int selectedType;
extern const int WINDOW_W;
extern const int WINDOW_H;
extern const Color BG, PANEL, PANEL_LIGHT, TEXT_MAIN, TEXT_MUTED, ACCENT, SLOT_GREEN, SLOT_RED;

void SetMessage(const char* text);
void ClearInput();
void InitializeParking(Vehicle* slots);
void SaveRecords(const Vehicle* slots);
void LoadRecords(Vehicle* slots);
int FindVehicle(const Vehicle* slots, const char* number);
int FindEmptySlot(const Vehicle* slots);
int CountOccupied(const Vehicle* slots);
double CalculateFee(time_t entryTime);
void RegisterVehicle(Vehicle* slots);
void RemoveVehicle(Vehicle* slots);
void SearchVehicle(const Vehicle* slots);
string FormatTime(time_t value);

void DrawLabel(const char* value, int x, int y, int size, Color color);
void DrawButton(Rectangle area, const char* label, bool active = false);
bool ButtonClicked(Rectangle area);
void DrawPanel(Rectangle area);
void DrawInputBox(Rectangle area, const char* caption, const char* value, bool focused);
void DrawSidebar();
void DrawTopBar(const char* title, const char* subtitle);
void DrawStatCard(Rectangle area, const char* heading, const char* value, const char* note, Color accent);
void DrawDashboard(const Vehicle* slots);
void DrawFormScreen(const char* title, const char* subtitle, const char* action, int mode);
void DrawRecords(const Vehicle* slots);
void DrawHelp();
void HandleSidebarClicks();
void ReadNumberInput();

#endif
