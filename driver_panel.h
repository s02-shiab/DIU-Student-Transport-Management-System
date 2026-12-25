// Member 2
#ifndef DRIVER_PANEL_H
#define DRIVER_PANEL_H

#include "common.h"

extern Driver currentDriver;
extern int isDriverLoggedIn;
void loginDriver(void);
int requireDriverLogin(void);
void viewDriverProfile(void);
void viewAssignedBus(void);
void viewAssignedRoute(void);
void viewDailySchedule(void);
void viewPassengerList(void);
void forgotDriverPassword(void);
int saveCurrentDriver(void);
void updateDriverField(int field);
void changeDriverPassword(void);
void driverProfileMenu(void);
void driverPanel(void);

#endif
