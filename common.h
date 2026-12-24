#ifndef DIU_COMMON_H
#define DIU_COMMON_H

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
static int uiIsTerminal(void) {
#ifdef _WIN32
    return _isatty(_fileno(stdout));
#else
    return isatty(fileno(stdout));
#endif
} static void uiSetColor(int color) { if (!uiIsTerminal()) return;
#ifdef _WIN32
    { static const WORD attr[] = {7, 10, 12, 14, 11, 15};
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attr[color]); }
#else
    {
        static const char *code[] = {"\033[0m", "\033[92m", "\033[91m", "\033[93m", "\033[96m", "\033[97m"};
        fputs(code[color], stdout); }
#endif
} static int uiHasAny(const char *text, const char *words[]) { int i;
    for (i = 0; words[i] != NULL; i++) if (strstr(text, words[i]) != NULL) return 1;
    return 0; } static int uiPickColor(const char *fmt) {
    static const char *red[] = {"Invalid", "INVALID", "Wrong", "not found", "Error", "already", "Too many",
                                "not match", "cannot", "Please login first", "is full", "No driver with",
                                "Please enter a number", "too short", "Too short", "Too long", "empty",
                                "does not match", "still ", "Sorry", NULL};
    static const char *green[] = {"successful", "Welcome", "submitted", "marked as resolved",
                                  "reset for", "VALID CARD", NULL};
    static const char *yellow[] = {"cancelled", "Cancelled", "aborted", "not completed", "pending",
                                   "Pending", "Enter Your Choice", "Logged in as", "Notifications:",
                                   "DEMO", "Demo", NULL};
    static const char *cyan[] = {"==========", "--- ", "+---", "|  ", NULL};
    if (uiHasAny(fmt, red))    return UI_RED;
    if (uiHasAny(fmt, green))  return UI_GREEN;
    if (uiHasAny(fmt, yellow)) return UI_YELLOW;
    if (uiHasAny(fmt, cyan))   return UI_CYAN;
    if (isdigit((unsigned char)fmt[0]) && strstr(fmt, ". ") != NULL) return UI_WHITE;
    return UI_DEFAULT; }
#define LOG_FILE "activity.log"
static char logActor[60] = "GUEST"; void setActor(const char *fmt, ...) { va_list ap;
    va_start(ap, fmt); vsnprintf(logActor, sizeof(logActor), fmt, ap); va_end(ap); }
void logActivity(const char *rawText) { FILE *fp; char text[500], ts[24];
    int i = 0, j = 0; time_t now; while (rawText[i] == '\n' || rawText[i] == ' ')
        i++; for (; rawText[i] != '\0' && j < (int)sizeof(text) - 1; i++)
        text[j++] = (rawText[i] == '\n') ? ' ' : rawText[i];
    while (j > 0 && text[j - 1] == ' ') j--; text[j] = '\0'; if (j == 0) return;
    fp = fopen(LOG_FILE, "a"); if (fp == NULL) return; now = time(NULL);
    strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(fp, "%s | %-26s | %s\n", ts, logActor, text); fclose(fp); }
static int uiShouldLog(const char *fmt) {
    static const char *words[] = {"successful", "has been cancelled", "free again", "marked as resolved",
                                  "Password reset", "submitted", "Wrong ", "Too many", "VALID CARD", NULL};
    return uiHasAny(fmt, words); } int uiPrintf(const char *fmt, ...) { va_list ap;
    char text[1024]; int r; va_start(ap, fmt);
    r = vsnprintf(text, sizeof(text), fmt, ap); va_end(ap);
    uiSetColor(uiPickColor(fmt)); fputs(text, stdout); uiSetColor(UI_DEFAULT);
    if (uiShouldLog(fmt)) logActivity(text); return r; }
#define printf uiPrintf
void clearScreen(void) { int rc; if (!uiIsTerminal()) return;
#ifdef _WIN32
    rc = system("cls");
#else
    rc = system("clear");
#endif
    (void)rc; } void printBanner(void) { uiSetColor(UI_YELLOW);
    fputs("\n        ______________________________\n"
          "       |  ____  ____  ____  ____  ___ |\n"
          "       | |____||____||____||____||___||\n"
          "       |___(o)____________________(o)_|\n\n", stdout);
    uiSetColor(UI_CYAN);
    fputs("   +-----------------------------------------+\n   |  DIU SMART TRANSPORT MANAGEMENT SYSTEM  |\n   +-----------------------------------------+\n\n", stdout);
    uiSetColor(UI_DEFAULT); }
#ifndef STRUCTS_H
#define STRUCTS_H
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
    char gender[MAX_GENDER]; } Student; typedef struct { int  driverId;
    char name[MAX_NAME]; char phone[MAX_PHONE]; char password[MAX_PASS];
    int  busNumber; int  routeId; } Driver; typedef struct { int busNumber;
    int capacity; int driverId; } Bus; typedef struct { int   routeId;
    char  startPoint[MAX_PLACE]; char  destination[MAX_PLACE];
    char  pickupLocation[MAX_PLACE]; float semesterFee; } Route; typedef struct {
    int  scheduleId; int  busNumber; int  routeId; int  driverId;
    char pickupTime[MAX_TIME]; char departureTime[MAX_TIME];
    char returnTime[MAX_TIME]; } Schedule; typedef struct { int  bookingId;
    char studentId[MAX_ID]; int  routeId; int  busNumber; int  seatNumber;
    int  status; } Booking; typedef struct { int   paymentId;
    char  studentId[MAX_ID]; int   routeId; float amount; int   status;
    char  date[MAX_TIME + 2]; char  semester[MAX_SEM]; } Payment; typedef struct {
    int  complaintId; char studentId[MAX_ID]; char type[MAX_NAME];
    char message[MAX_TEXT]; int  status; } Complaint; typedef struct {
    int  commentId; int  complaintId; char role[8]; char date[20];
    char text[MAX_TEXT]; } Comment; typedef struct { int  volunteerId;
    char name[MAX_NAME]; char phone[MAX_PHONE]; char password[MAX_PASS];
    int  busNumber; } Volunteer; typedef struct { int  issueId; int  busNumber;
    int  volunteerId; char date[20]; char type[30]; int  status; char text[MAX_TEXT];
} Issue;
#endif
#define ADMIN_USER "admin"
#define ADMIN_PASS "admin123"
Student currentStudent; int isLoggedIn = 0; int driverExists(int driverId);
int loadIssues(Issue list[], int max); int loadVolunteers(Volunteer list[], int max);
void facultyPanel(void);
void requestPicnicReservation(const char *role, const char *userId);
void createPicnicTrip(const char *role, const char *userId);
void myPicnicReservations(const char *role, const char *userId);
void manageFacultyBuses(void); void picnicManagementMenu(void);
void clearInputBuffer(void) { int c; while ((c = getchar()) != '\n' && c != EOF) ;
    if (c == EOF) exit(0); } int readInt(void) { int value, ok;
    while ((ok = scanf("%d", &value)) != 1) { if (ok == EOF) exit(0);
        clearInputBuffer(); printf("Invalid input! Please enter a number: "); }
    clearInputBuffer(); return value; } void pressEnter(void) { int c;
    printf("\nPress Enter to continue..."); c = getchar();
    while (c != '\n' && c != EOF) c = getchar(); clearScreen(); }
void comingSoon(const char *feature) {
    printf("\n[%s] will be built in a later step.\n", feature); pressEnter(); }
int readRange(const char *prompt, int min, int max) { int value; do {
        printf("%s", prompt); value = readInt(); if (value < min || value > max)
            printf("Please enter a number between %d and %d.\n", min, max);
    } while (value < min || value > max); return value; }
float readFloat(const char *prompt, float min, float max) { float value; int ok; do {
        printf("%s", prompt); ok = scanf("%f", &value); clearInputBuffer();
        if (ok != 1 || value < min || value > max) {
            printf("Please enter a number between %.0f and %.0f.\n", min, max);
            ok = 0; } } while (!ok); return value; }
void readWord(const char *prompt, char *dest, int size) { char buf[100];
    char *start, *end; while (1) { printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) { dest[0] = '\0'; return; }
        if (strchr(buf, '\n') == NULL) clearInputBuffer();
        buf[strcspn(buf, "\n")] = '\0'; start = buf; while (*start == ' ') start++;
        end = start + strlen(start); while (end > start && end[-1] == ' ') end--;
        *end = '\0'; if (strlen(start) == 0) { printf("This cannot be empty!\n");
            continue; } if ((int)strlen(start) >= size) {
            printf("Too long! Maximum %d characters.\n", size - 1); continue; }
        strcpy(dest, start); for (end = dest; *end != '\0'; end++) if (*end == ' ')
                *end = '_'; return; } } void spaced(const char *src, char *dst) {
    int i; for (i = 0; src[i] != '\0'; i++) dst[i] = (src[i] == '_') ? ' ' : src[i];
    dst[i] = '\0'; } void printName(const char *text) { int i;
    for (i = 0; text[i] != '\0'; i++) putchar(text[i] == '_' ? ' ' : text[i]); }
int isValidPhone(const char *phone) { int i; if (strlen(phone) != 11) return 0;
    for (i = 0; phone[i] != '\0'; i++) if (!isdigit((unsigned char)phone[i]))
            return 0; return 1; } int isValidStudentId(const char *id) {
    int i, len = (int)strlen(id); if (len < 10 || len > 12) return 0;
    for (i = 0; i < len; i++) { if (i == 3 || i == 6) { if (id[i] != '-') return 0; }
        else if (!isdigit((unsigned char)id[i])) return 0; } return 1; }
int parseStudentLine(const char *line, Student *s) {
    int got = sscanf(line, "%14s %49s %29s %14s %19s %11s",
                     s->studentId, s->name, s->department, s->phone, s->password, s->gender);
    if (got == 5) strcpy(s->gender, "Not_set"); return got >= 5; }
const char *genderShown(const char *raw) { static char buf[MAX_GENDER + 2];
    spaced(raw, buf); return buf; } void chooseGender(char *dest) { int choice;
    printf("\nGender:\n"); printf("1. Male\n"); printf("2. Female\n");
    printf("3. Other\n"); choice = readRange("Choose (1-3): ", 1, 3);
    strcpy(dest, choice == 1 ? "Male" : choice == 2 ? "Female" : "Other"); }
int studentIdExists(const char *id) { Student s; char line[200];
    FILE *fp = fopen(STUDENT_FILE, "r"); if (fp == NULL) return 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseStudentLine(line, &s) && strcmp(s.studentId, id) == 0) { fclose(fp);
            return 1; } } fclose(fp); return 0; } void registerStudent(void) {
    Student s; FILE *fp; printf("\n--- Student Registration ---\n"); printf("\n"); do
    { printf("Student ID (example 231-15-001): "); scanf("%14s", s.studentId);
        clearInputBuffer(); if (!isValidStudentId(s.studentId))
            printf("Invalid Student ID! Use the format 231-15-001 (3 digits - 2 digits - 3 to 5 digits).\n");
    } while (!isValidStudentId(s.studentId)); if (studentIdExists(s.studentId)) {
        printf("\nThis Student ID is already registered!\n"); pressEnter(); return; }
    readWord("Name: ", s.name, MAX_NAME);
    readWord("Department: ", s.department, MAX_DEPT); chooseGender(s.gender); do {
        printf("Phone (11 digits): "); scanf("%14s", s.phone); clearInputBuffer();
        if (!isValidPhone(s.phone)) printf("Invalid phone number! Try again.\n");
    } while (!isValidPhone(s.phone)); do { printf("Password (min 4 characters): ");
        scanf("%19s", s.password); clearInputBuffer(); if (strlen(s.password) < 4)
            printf("Password too short! Try again.\n");
    } while (strlen(s.password) < 4); fp = fopen(STUDENT_FILE, "a"); if (fp == NULL)
    { printf("\nError: could not open %s\n", STUDENT_FILE); pressEnter(); return; }
    fprintf(fp, "%s %s %s %s %s %s\n",
            s.studentId, s.name, s.department, s.phone, s.password, s.gender);
    fclose(fp); setActor("GUEST (new %s)", s.studentId);
    printf("\nRegistration successful! You can now login.\n"); setActor("GUEST");
    pressEnter(); } void loginStudent(void) { char id[MAX_ID], pass[MAX_PASS];
    char line[200]; Student s; FILE *fp; int found = 0; if (isLoggedIn) {
        printf("\nYou are already logged in as "); printName(currentStudent.name);
        printf(".\n"); pressEnter(); return; } printf("\n--- Student Login ---\n");
    printf("Student ID: "); scanf("%14s", id); clearInputBuffer();
    printf("Password: "); scanf("%19s", pass); clearInputBuffer();
    fp = fopen(STUDENT_FILE, "r"); if (fp == NULL) {
        printf("\nNo student is registered yet. Please register first.\n");
        pressEnter(); return; } while (fgets(line, sizeof(line), fp) != NULL) {
        if (!parseStudentLine(line, &s)) continue;
        if (strcmp(s.studentId, id) == 0 && strcmp(s.password, pass) == 0) {
            found = 1; break; } } fclose(fp); if (found) { currentStudent = s;
        isLoggedIn = 1; setActor("STUDENT %s", s.studentId);
        printf("\nLogin successful! Welcome, "); printName(s.name); printf("!\n"); }
    else { setActor("GUEST (tried %s)", id);
        printf("\nWrong Student ID or password.\n"); setActor("GUEST");
        printf("Forgot your password? Use option 3 in the Student Panel.\n"); }
    pressEnter(); } int requireLogin(void) { if (!isLoggedIn) {
        printf("\nPlease login first (option 2).\n"); pressEnter(); return 0; }
    return 1; } void viewProfile(void) { int i;
    printf("\n========== STUDENT PROFILE ==========\n\n");
    printf("Student ID : %s\n", currentStudent.studentId); printf("Name       : ");
    printName(currentStudent.name); printf("\n"); printf("Department : ");
    printName(currentStudent.department); printf("\n");
    printf("Gender     : %s\n", genderShown(currentStudent.gender));
    printf("Phone      : %s\n", currentStudent.phone); printf("Password   : ");
    for (i = 0; currentStudent.password[i] != '\0'; i++) putchar('*'); printf("\n");
    pressEnter(); }
#define MAX_BUSES 100

#endif /* DIU_COMMON_H */
