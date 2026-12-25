// Member 2
#ifndef VOLUNTEER_PANEL_H
#define VOLUNTEER_PANEL_H

#include "common.h"

extern Volunteer currentVolunteer;
extern int isVolunteerLoggedIn;
int markBoarded(int bus, const char *studentId);
int volunteerBusNow(void);
void loginVolunteer(void);
int requireVolunteerLogin(void);
void forgotVolunteerPassword(void);
int saveCurrentVolunteer(void);
void viewVolunteerProfile(void);
void changeVolunteerPhone(void);
void changeVolunteerPassword(void);
void volunteerProfileMenu(void);
void volunteerPassengerList(void);
void invalidCard(const char *id, const char *reason);
void checkTransportCard(void);
void markBoarding(void);
void reportProblem(void);
void viewMyProblemReports(void);
void volunteerPanel(void);

#endif
