#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdlib.h>
#include <stdarg.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif
enum { UI_DEFAULT, UI_GREEN, UI_RED, UI_YELLOW, UI_CYAN, UI_WHITE };
#define LOG_FILE "activity.log"
#define printf uiPrintf
#define MAX_ID         15
#define MAX_NAME       50
#define MAX_DEPT       30
#define MAX_PHONE      15
#define MAX_PASS       20
#define MAX_PLACE      40
#define MAX_TIME       10
#define MAX_TEXT       200
#define MAX_SEM        20
#define MAX_GENDER     12
#define MAX_VOLUNTEERS 50
#define MAX_ISSUES     100
#define STUDENT_FILE    "students.txt"
#define DRIVER_FILE     "drivers.txt"
#define BUS_FILE        "buses.txt"
#define ROUTE_FILE      "routes.txt"
#define BOOKING_FILE    "bookings.txt"
#define PAYMENT_FILE    "payments.txt"
#define COMPLAINT_FILE  "complaints.txt"
#define SCHEDULE_FILE   "schedules.txt"
#define COMMENT_FILE    "comments.txt"
#define VOLUNTEER_FILE  "volunteers.txt"
#define ATTENDANCE_FILE "attendance.txt"
#define ISSUE_FILE      "issues.txt"
typedef struct { char studentId[MAX_ID]; char name[MAX_NAME];
    char department[MAX_DEPT]; char phone[MAX_PHONE]; char password[MAX_PASS];
    char gender[MAX_GENDER]; } Student;
typedef struct { int  driverId;
    char name[MAX_NAME]; char phone[MAX_PHONE]; char password[MAX_PASS];
    int  busNumber; int  routeId; } Driver;
typedef struct { int busNumber;
    int capacity; int driverId; } Bus;
typedef struct { int   routeId;
    char  startPoint[MAX_PLACE]; char  destination[MAX_PLACE];
    char  pickupLocation[MAX_PLACE]; float semesterFee; } Route;
typedef struct {
    int  scheduleId; int  busNumber; int  routeId; int  driverId;
    char pickupTime[MAX_TIME]; char departureTime[MAX_TIME];
    char returnTime[MAX_TIME]; } Schedule;
typedef struct { int  bookingId;
    char studentId[MAX_ID]; int  routeId; int  busNumber; int  seatNumber;
    int  status; } Booking;
typedef struct { int   paymentId;
    char  studentId[MAX_ID]; int   routeId; float amount; int   status;
    char  date[MAX_TIME + 2]; char  semester[MAX_SEM]; } Payment;
typedef struct {
    int  complaintId; char studentId[MAX_ID]; char type[MAX_NAME];
    char message[MAX_TEXT]; int  status; } Complaint;
typedef struct {
    int  commentId; int  complaintId; char role[8]; char date[20];
    char text[MAX_TEXT]; } Comment;
typedef struct { int  volunteerId;
    char name[MAX_NAME]; char phone[MAX_PHONE]; char password[MAX_PASS];
    int  busNumber; } Volunteer;
typedef struct { int  issueId; int  busNumber;
    int  volunteerId; char date[20]; char type[30]; int  status; char text[MAX_TEXT];
} Issue;
#define ADMIN_USER "admin"
#define ADMIN_PASS "admin123"
#define MAX_BUSES 100
#define MAX_ROUTES 50
#define MAX_SCHEDULES 100
#define MAX_BOOKINGS 500
#define MAX_PAYMENTS 500
#define SEMESTER_FILE "semester.txt"
#define MAX_DRIVERS 50
#define MAX_STUDENTS 500
#define MAX_COMPLAINTS 200
#define MAX_COMMENTS 300
#define MAX_NOTES 20
#define MSG_LEN   200
#define LOG_LINE 300
#define FACULTY_FILE "faculty.txt"
#define FACULTY_BUS_FILE "faculty_buses.txt"
#define FACULTY_BOOK_FILE "faculty_bookings.txt"
#define PICNIC_FILE "picnics.txt"
#define PICNIC_BOOK_FILE "picnic_bookings.txt"
#define MAX_FACULTY 200
#define MAX_FBUS 100
#define MAX_FBOOK 500
#define MAX_TRIPS 100
#define MAX_PBOOK 500
typedef struct {
    char id[MAX_ID], name[MAX_NAME], department[MAX_DEPT], phone[MAX_PHONE], password[MAX_PASS];
} Faculty;
typedef struct { int busNo, capacity;
    char route[MAX_PLACE], pickup[MAX_PLACE], time[MAX_TIME]; } FacultyBus;
typedef struct { int bookingId, busNo, seatNo, status; char facultyId[MAX_ID];
} FacultyBooking;
typedef struct { int tripId, busNo, capacity;
    char title[MAX_NAME], destination[MAX_PLACE], date[16], depart[MAX_TIME], ret[MAX_TIME];
    char createdByRole[12], createdById[MAX_ID]; } Picnic;
typedef struct {
    int bookingId, tripId, status; /* 0 pending, 1 approved, 2 rejected, 3 cancelled */
    char role[12], userId[MAX_ID]; } PicnicBooking;

extern char currentSemester[MAX_SEM];
void setActor(const char *fmt, ...);
void logActivity(const char *rawText);
int uiPrintf(const char *fmt, ...);
void clearScreen(void);
void printBanner(void);
void clearInputBuffer(void);
int readInt(void);
void pressEnter(void);
void comingSoon(const char *feature);
int readRange(const char *prompt, int min, int max);
void readWord(const char *prompt, char *dest, int size);
void spaced(const char *src, char *dst);
void printName(const char *text);
int isValidPhone(const char *phone);
int parseStudentLine(const char *line, Student *s);
const char *genderShown(const char *raw);
int loadBuses(Bus list[], int max);
int findBus(Bus list[], int n, int busNumber);
int loadRoutes(Route list[], int max);
int findRoute(Route list[], int n, int routeId);
void printRouteTable(Route list[], int n);
void viewRoutes(void);
int isValidTime(const char *t);
void readTime(const char *prompt, char *dest);
void formatTime(const char *t, char *out);
int loadSchedules(Schedule list[], int max);
int findScheduleByBus(Schedule list[], int n, int busNumber);
void printScheduleTable(Schedule list[], int n);
void viewSchedules(void);
void routeLabel(Route routes[], int rn, int routeId, char *out);
int loadBookings(Booking list[], int max);
int countBooked(Booking list[], int n, int busNumber);
int findActiveBooking(Booking list[], int n, const char *studentId);
int saveBookings(Booking list[], int n);
void autoSemester(char *out);
void loadSemester(void);
const char *semesterShown(const char *raw);
int loadPayments(Payment list[], int max);
int findPayment(Payment list[], int n, const char *studentId, int routeId);
void printPaymentTable(Payment list[], int n, int showStudent);
int loadDrivers(Driver list[], int max);
int saveDrivers(Driver list[], int n);
int findDriver(Driver list[], int n, int driverId);
void getDriverAssignment(int driverId, int *busNumber, int *routeId);
void readPhone(const char *prompt, char *dest);
void readPassword(const char *prompt, char *dest);
int loadStudents(Student list[], int max);
int saveStudents(Student list[], int n);
void readLine(const char *prompt, char *dest, int size);
int loadComplaints(Complaint list[], int max);
int findComplaint(Complaint list[], int n, int id);
int loadComments(Comment list[], int max);
void addComment(int complaintId, const char *role, const char *text);
int countComments(Comment list[], int n, int complaintId);
void printCommentsOf(Comment list[], int n, int complaintId);
void printComplaints(Complaint list[], int n, int showStudent);
void cardNumber(int paymentId, char *out);
int loadVolunteers(Volunteer list[], int max);
int saveVolunteers(Volunteer list[], int n);
int findVolunteer(Volunteer list[], int n, int id);
int loadIssues(Issue list[], int max);
void printIssues(Issue list[], int n);
void todayString(char *out);
int boardedToday(int bus, const char *studentId, char *timeOut);
int collectPassengers(int bus, Booking out[], int max);
void showExtraBoarders(int bus, Booking pass[], int count);
void showPassengers(int bus);
int loadFacultyBuses(FacultyBus a[],int max);

#endif
