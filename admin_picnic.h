// Member 1
#ifndef ADMIN_PICNIC_H
#define ADMIN_PICNIC_H

#include "common.h"

int loadPicnics(Picnic a[],int max);
int loadPicnicBookings(PicnicBooking a[],int max);
void createPicnicTrip(const char *role,const char *userId);
void adminCreatePicnic(void);
void viewPicnicTrips(void);
void requestPicnicReservation(const char *role,const char *userId);
void myPicnicReservations(const char *role,const char *userId);
void managePicnicReservations(void);
void picnicManagementMenu(void);

#endif
