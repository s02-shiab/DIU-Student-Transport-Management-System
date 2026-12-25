// Member 1
#ifndef ADMIN_PANEL_H
#define ADMIN_PANEL_H

#include "common.h"

float readFloat(const char *prompt, float min, float max);
int saveBuses(Bus list[], int n);
int driverBusyElsewhere(Bus list[], int n, int driverId, int busNumber);
void printBusTable(Bus list[], int n);
void addBus(void);
void viewBuses(void);
void updateBus(void);
void deleteBus(void);
void manageBuses(void);
int saveRoutes(Route list[], int n);
void addRoute(void);
void updateRoute(void);
void deleteRoute(void);
void manageRoutes(void);
int saveSchedules(Schedule list[], int n);
int findScheduleById(Schedule list[], int n, int id);
void addSchedule(void);
void updateSchedule(void);
void deleteSchedule(void);
void manageSchedules(void);
void viewAllPayments(void);
void searchPayments(void);
void setCurrentSemester(void);
void managePayments(void);
int driverExists(int driverId);
void printDriverTable(Driver list[], int n);
void addDriver(void);
void viewDrivers(void);
void updateDriver(void);
void deleteDriver(void);
void adminResetDriverPassword(void);
void manageDrivers(void);
int saveComplaints(Complaint list[], int n);
void deleteCommentsOf(int complaintId);
void viewAllComplaints(void);
void resolveComplaint(void);
void deleteComplaint(void);
void viewComplaintThread(void);
void addAdminComment(void);
void manageComplaints(void);
void printDashboard(void);
void printStudentTable(Student list[], int n);
void viewAllStudents(void);
void searchStudent(void);
void adminResetPassword(void);
void deleteStudent(void);
void manageStudents(void);
void printBookingTable(Booking list[], int n);
void viewAllBookings(void);
void viewBookingsByBus(void);
void adminCancelBooking(void);
void manageBookings(void);
void printBar(int percent);
int isPendingBooking(Booking *b, Payment pays[], int pn);
void studentReport(void);
void busOccupancyReport(void);
void bookingReport(void);
void paymentReport(void);
void pendingPaymentsList(void);
void complaintReport(void);
int showLogEntries(int keep, const char *filter);
void viewActivityLog(void);
void viewReports(void);
int saveIssues(Issue list[], int n);
void printVolunteerTable(Volunteer list[], int n);
int readVolunteerBus(const char *prompt);
void addVolunteer(void);
void viewVolunteers(void);
void updateVolunteer(void);
void deleteVolunteer(void);
void resetVolunteerPassword(void);
void viewProblemReports(void);
void resolveProblemReport(void);
void adminAttendance(void);
void manageVolunteers(void);
void manageFacultyBuses(void);
int adminLogin(void);
void adminPanel(void);

#endif
