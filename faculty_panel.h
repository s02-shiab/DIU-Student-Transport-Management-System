// Member 1
#ifndef FACULTY_PANEL_H
#define FACULTY_PANEL_H

#include "common.h"

extern Faculty currentFaculty;
extern int isFacultyLoggedIn;
int loadFaculty(Faculty a[], int max);
int facultyExists(const char *id);
void registerFaculty(void);
void facultyLogin(void);
void viewFacultyBuses(void);
int loadFacultyBookings(FacultyBooking a[],int max);
void bookFacultyBus(void);
void viewFacultyBooking(void);
void facultyPanel(void);

#endif
