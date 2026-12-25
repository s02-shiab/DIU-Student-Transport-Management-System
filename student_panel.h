// Member 3
#ifndef STUDENT_PANEL_H
#define STUDENT_PANEL_H

#include "common.h"

extern Student currentStudent;
extern int isLoggedIn;
int isValidStudentId(const char *id);
void chooseGender(char *dest);
int studentIdExists(const char *id);
void registerStudent(void);
void loginStudent(void);
int requireLogin(void);
void viewProfile(void);
int isSeatTaken(Booking list[], int n, int busNumber, int seat);
void printSeatMap(Booking list[], int n, int busNumber, int capacity);
void bookSeat(void);
void viewMyBookings(void);
void cancelBooking(void);
void printReceipt(Payment p, const char *label);
void semesterPayment(void);
void paymentHistory(void);
void forgotPassword(void);
int countAdminComments(Comment list[], int n, int complaintId);
void submitComplaint(void);
void viewMyComplaints(void);
void replyToComplaint(void);
void studentComplaintMenu(void);
int saveCurrentStudent(void);
void updateProfileField(int field);
void changePassword(void);
void studentProfileMenu(void);
void addNote(char notes[][MSG_LEN], int *count, const char *text);
int buildNotifications(char notes[][MSG_LEN]);
int countNotifications(void);
void viewNotifications(void);
void viewTransportCard(void);
void studentPanel(void);

#endif
