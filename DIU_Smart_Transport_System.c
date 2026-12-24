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
int loadBuses(Bus list[], int max) { FILE *fp = fopen(BUS_FILE, "r"); int n = 0;
    if (fp == NULL) return 0; while (n < max && fscanf(fp, "%d %d %d",
                             &list[n].busNumber, &list[n].capacity, &list[n].driverId) == 3)
        n++; fclose(fp); return n; } int saveBuses(Bus list[], int n) { int i;
    FILE *fp = fopen(BUS_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %d %d\n", list[i].busNumber, list[i].capacity, list[i].driverId);
    fclose(fp); return 1; } int findBus(Bus list[], int n, int busNumber) { int i;
    for (i = 0; i < n; i++) if (list[i].busNumber == busNumber) return i; return -1;
} int driverBusyElsewhere(Bus list[], int n, int driverId, int busNumber) { int i;
    for (i = 0; i < n; i++)
        if (list[i].driverId == driverId && list[i].busNumber != busNumber) return 1;
    return 0; } void printBusTable(Bus list[], int n) { int i;
    printf("\n%-10s %-10s %-15s\n", "Bus No", "Capacity", "Driver ID");
    printf("----------------------------------\n"); for (i = 0; i < n; i++) {
        printf("%-10d %-10d ", list[i].busNumber, list[i].capacity);
        if (list[i].driverId == 0) printf("%-15s\n", "Not assigned"); else
            printf("%-15d\n", list[i].driverId); } } void addBus(void) {
    Bus list[MAX_BUSES]; Bus b; FILE *fp; int n = loadBuses(list, MAX_BUSES);
    printf("\n--- Add New Bus ---\n"); if (n >= MAX_BUSES) {
        printf("Bus list is full!\n"); pressEnter(); return; }
    b.busNumber = readRange("Bus Number (1-9999): ", 1, 9999);
    if (findBus(list, n, b.busNumber) != -1) {
        printf("\nA bus with this number already exists!\n"); pressEnter(); return; }
    b.capacity = readRange("Capacity (1-60 seats): ", 1, 60);
    b.driverId = readRange("Driver ID (0 = not assigned): ", 0, 9999);
    if (b.driverId != 0 && !driverExists(b.driverId)) {
        printf("\nNo driver with this ID. Add the driver first (Manage Drivers).\n");
        pressEnter(); return; }
    if (b.driverId != 0 && driverBusyElsewhere(list, n, b.driverId, b.busNumber)) {
        printf("\nThis driver is already assigned to another bus!\n"); pressEnter();
        return; } fp = fopen(BUS_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", BUS_FILE); pressEnter(); return; }
    fprintf(fp, "%d %d %d\n", b.busNumber, b.capacity, b.driverId); fclose(fp);
    printf("\nBus %d added successfully!\n", b.busNumber); pressEnter(); }
void viewBuses(void) { Bus list[MAX_BUSES]; int n = loadBuses(list, MAX_BUSES);
    printf("\n--- Available Buses ---\n"); if (n == 0)
        printf("\nNo bus found. Please add a bus first.\n"); else {
        printBusTable(list, n); printf("\nTotal buses: %d\n", n); } pressEnter(); }
void updateBus(void) { Bus list[MAX_BUSES]; int n = loadBuses(list, MAX_BUSES);
    int number, pos, newDriver; printf("\n--- Update Bus ---\n"); if (n == 0) {
        printf("\nNo bus found. Please add a bus first.\n"); pressEnter(); return; }
    printBusTable(list, n);
    number = readRange("\nEnter Bus Number to update: ", 1, 9999);
    pos = findBus(list, n, number); if (pos == -1) { printf("\nBus not found!\n");
        pressEnter(); return; }
    list[pos].capacity = readRange("New Capacity (1-60 seats): ", 1, 60);
    newDriver = readRange("New Driver ID (0 = not assigned): ", 0, 9999);
    if (newDriver != 0 && !driverExists(newDriver)) {
        printf("\nNo driver with this ID. Add the driver first (Manage Drivers).\n");
        pressEnter(); return; }
    if (newDriver != 0 && driverBusyElsewhere(list, n, newDriver, number)) {
        printf("\nThis driver is already assigned to another bus!\n"); pressEnter();
        return; } list[pos].driverId = newDriver; if (saveBuses(list, n))
        printf("\nBus %d updated successfully!\n", number); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteBus(void) { Bus list[MAX_BUSES]; int n = loadBuses(list, MAX_BUSES);
    int number, pos, i; char confirm; printf("\n--- Delete Bus ---\n"); if (n == 0) {
        printf("\nNo bus found. Please add a bus first.\n"); pressEnter(); return; }
    printBusTable(list, n);
    number = readRange("\nEnter Bus Number to delete: ", 1, 9999);
    pos = findBus(list, n, number); if (pos == -1) { printf("\nBus not found!\n");
        pressEnter(); return; }
    printf("Are you sure you want to delete bus %d? (y/n): ", number);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--; if (saveBuses(list, n))
        printf("\nBus %d deleted successfully!\n", number); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void manageBuses(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE BUSES ==========\n\n");
        printf("1. Add New Bus\n"); printf("2. View Available Buses\n");
        printf("3. Update Bus Information\n"); printf("4. Delete Bus\n");
        printf("5. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1: addBus();     break;
        case 2: viewBuses();  break; case 3: updateBus();  break;
        case 4: deleteBus();  break; case 5: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 5); }
#define MAX_ROUTES 50
int loadRoutes(Route list[], int max) { FILE *fp = fopen(ROUTE_FILE, "r"); int n = 0;
    if (fp == NULL) return 0; while (n < max && fscanf(fp, "%d %39s %39s %39s %f",
                             &list[n].routeId, list[n].startPoint, list[n].destination,
                             list[n].pickupLocation, &list[n].semesterFee) == 5) n++;
    fclose(fp); return n; } int saveRoutes(Route list[], int n) { int i;
    FILE *fp = fopen(ROUTE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %s %s %.2f\n", list[i].routeId, list[i].startPoint,
                list[i].destination, list[i].pickupLocation, list[i].semesterFee);
    fclose(fp); return 1; } int findRoute(Route list[], int n, int routeId) { int i;
    for (i = 0; i < n; i++) if (list[i].routeId == routeId) return i; return -1; }
void printRouteTable(Route list[], int n) { int i;
    char a[MAX_PLACE], b[MAX_PLACE], c[MAX_PLACE];
    printf("\n%-5s %-16s %-14s %-20s %-10s\n", "ID", "Starting Point", "Destination", "Pickup Location", "Fee (BDT)");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { spaced(list[i].startPoint, a);
        spaced(list[i].destination, b); spaced(list[i].pickupLocation, c);
        printf("%-5d %-16s %-14s %-20s %-10.2f\n", list[i].routeId, a, b, c, list[i].semesterFee);
    } } void addRoute(void) { Route list[MAX_ROUTES]; Route r; FILE *fp;
    int n = loadRoutes(list, MAX_ROUTES); int i, maxId = 0;
    printf("\n--- Add New Route ---\n"); if (n >= MAX_ROUTES) {
        printf("Route list is full!\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) if (list[i].routeId > maxId) maxId = list[i].routeId;
    r.routeId = maxId + 1; printf("Route ID will be: %d\n", r.routeId);
    readWord("Starting Point: ", r.startPoint, MAX_PLACE);
    readWord("Destination: ", r.destination, MAX_PLACE);
    readWord("Pickup Location: ", r.pickupLocation, MAX_PLACE);
    r.semesterFee = readFloat("Semester Fee (BDT): ", 0, 100000);
    fp = fopen(ROUTE_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", ROUTE_FILE); pressEnter(); return; }
    fprintf(fp, "%d %s %s %s %.2f\n", r.routeId, r.startPoint, r.destination,
            r.pickupLocation, r.semesterFee); fclose(fp);
    printf("\nRoute %d added successfully!\n", r.routeId); pressEnter(); }
void viewRoutes(void) { Route list[MAX_ROUTES]; int n = loadRoutes(list, MAX_ROUTES);
    printf("\n--- Available Routes ---\n"); if (n == 0)
        printf("\nNo route found yet.\n"); else { printRouteTable(list, n);
        printf("\nTotal routes: %d\n", n); } pressEnter(); } void updateRoute(void) {
    Route list[MAX_ROUTES]; int n = loadRoutes(list, MAX_ROUTES); int id, pos;
    printf("\n--- Update Route ---\n"); if (n == 0) {
        printf("\nNo route found. Please add a route first.\n"); pressEnter();
        return; } printRouteTable(list, n);
    id = readRange("\nEnter Route ID to update: ", 1, 9999);
    pos = findRoute(list, n, id); if (pos == -1) { printf("\nRoute not found!\n");
        pressEnter(); return; }
    readWord("New Starting Point: ", list[pos].startPoint, MAX_PLACE);
    readWord("New Destination: ", list[pos].destination, MAX_PLACE);
    readWord("New Pickup Location: ", list[pos].pickupLocation, MAX_PLACE);
    list[pos].semesterFee = readFloat("New Semester Fee (BDT): ", 0, 100000);
    if (saveRoutes(list, n)) printf("\nRoute %d updated successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteRoute(void) { Route list[MAX_ROUTES];
    int n = loadRoutes(list, MAX_ROUTES); int id, pos, i; char confirm;
    printf("\n--- Delete Route ---\n"); if (n == 0) {
        printf("\nNo route found. Please add a route first.\n"); pressEnter();
        return; } printRouteTable(list, n);
    id = readRange("\nEnter Route ID to delete: ", 1, 9999);
    pos = findRoute(list, n, id); if (pos == -1) { printf("\nRoute not found!\n");
        pressEnter(); return; }
    printf("Are you sure you want to delete route %d? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveRoutes(list, n)) printf("\nRoute %d deleted successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void manageRoutes(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE ROUTES ==========\n\n");
        printf("1. Add New Route\n"); printf("2. View Available Routes\n");
        printf("3. Update Route\n"); printf("4. Delete Route\n");
        printf("5. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1: addRoute();     break;
        case 2: viewRoutes();   break; case 3: updateRoute();  break;
        case 4: deleteRoute();  break; case 5: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 5); }
#define MAX_SCHEDULES 100
int isValidTime(const char *t) { int h, m, i; if (strlen(t) != 5 || t[2] != ':')
        return 0; for (i = 0; i < 5; i++)
        if (i != 2 && !isdigit((unsigned char)t[i])) return 0;
    h = (t[0] - '0') * 10 + (t[1] - '0'); m = (t[3] - '0') * 10 + (t[4] - '0');
    return (h <= 23 && m <= 59); } void readTime(const char *prompt, char *dest) {
    char t[MAX_TIME]; while (1) { printf("%s", prompt); if (scanf("%9s", t) != 1) {
            strcpy(dest, "00:00"); return; } clearInputBuffer(); if (isValidTime(t))
            break;
        printf("Invalid time! Use 24-hour format HH:MM (example 07:30 or 16:45).\n");
    } strcpy(dest, t); } void formatTime(const char *t, char *out) {
    int h = 0, m = 0; sscanf(t, "%d:%d", &h, &m);
    sprintf(out, "%d:%02d %s", (h % 12 == 0) ? 12 : h % 12, m, (h >= 12) ? "PM" : "AM");
} int loadSchedules(Schedule list[], int max) { FILE *fp = fopen(SCHEDULE_FILE, "r");
    int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %d %d %d %9s %9s %9s",
                             &list[n].scheduleId, &list[n].busNumber, &list[n].routeId,
                             &list[n].driverId, list[n].pickupTime,
                             list[n].departureTime, list[n].returnTime) == 7) n++;
    fclose(fp); return n; } int saveSchedules(Schedule list[], int n) { int i;
    FILE *fp = fopen(SCHEDULE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %d %d %d %s %s %s\n", list[i].scheduleId, list[i].busNumber,
                list[i].routeId, list[i].driverId, list[i].pickupTime,
                list[i].departureTime, list[i].returnTime); fclose(fp); return 1; }
int findScheduleById(Schedule list[], int n, int id) { int i; for (i = 0; i < n; i++)
        if (list[i].scheduleId == id) return i; return -1; }
int findScheduleByBus(Schedule list[], int n, int busNumber) { int i;
    for (i = 0; i < n; i++) if (list[i].busNumber == busNumber) return i; return -1;
} void printScheduleTable(Schedule list[], int n) { Route routes[MAX_ROUTES];
    Bus buses[MAX_BUSES]; int rn = loadRoutes(routes, MAX_ROUTES);
    int bn = loadBuses(buses, MAX_BUSES); int i, pos, bp, driverId;
    char s1[MAX_PLACE], s2[MAX_PLACE], label[100];
    char t1[20], t2[20], t3[20], driver[12];
    printf("\n%-4s %-5s %-24s %-10s %-10s %-10s %-8s\n",
           "ID", "Bus", "Route", "Pickup", "Departure", "Return", "Driver");
    printf("----------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { pos = findRoute(routes, rn, list[i].routeId);
        if (pos == -1) strcpy(label, "(route removed)"); else {
            spaced(routes[pos].startPoint, s1); spaced(routes[pos].destination, s2);
            sprintf(label, "%s to %s", s1, s2); } formatTime(list[i].pickupTime, t1);
        formatTime(list[i].departureTime, t2); formatTime(list[i].returnTime, t3);
        bp = findBus(buses, bn, list[i].busNumber);
        driverId = (bp != -1) ? buses[bp].driverId : list[i].driverId;
        if (driverId == 0) strcpy(driver, "None"); else
            sprintf(driver, "%d", driverId);
        printf("%-4d %-5d %-24.24s %-10s %-10s %-10s %-8s\n",
               list[i].scheduleId, list[i].busNumber, label, t1, t2, t3, driver); } }
void addSchedule(void) { Schedule list[MAX_SCHEDULES]; Bus buses[MAX_BUSES];
    Route routes[MAX_ROUTES]; Schedule s; FILE *fp;
    int n = loadSchedules(list, MAX_SCHEDULES); int bn = loadBuses(buses, MAX_BUSES);
    int rn = loadRoutes(routes, MAX_ROUTES); int i, maxId = 0, busPos;
    printf("\n--- Add Bus Schedule ---\n"); if (bn == 0 || rn == 0) {
        printf("\nYou need at least one bus and one route first.\n");
        printf("(Admin Panel -> Manage Buses / Manage Routes)\n"); pressEnter();
        return; } if (n >= MAX_SCHEDULES) { printf("Schedule list is full!\n");
        pressEnter(); return; } for (i = 0; i < n; i++)
        if (list[i].scheduleId > maxId) maxId = list[i].scheduleId;
    s.scheduleId = maxId + 1; printBusTable(buses, bn);
    s.busNumber = readRange("\nBus Number: ", 1, 9999);
    busPos = findBus(buses, bn, s.busNumber); if (busPos == -1) {
        printf("\nBus not found!\n"); pressEnter(); return; }
    if (findScheduleByBus(list, n, s.busNumber) != -1) {
        printf("\nThis bus already has a schedule! Update or delete it first.\n");
        pressEnter(); return; } printRouteTable(routes, rn);
    s.routeId = readRange("\nRoute ID: ", 1, 9999);
    if (findRoute(routes, rn, s.routeId) == -1) { printf("\nRoute not found!\n");
        pressEnter(); return; } readTime("Pickup Time (HH:MM): ", s.pickupTime);
    readTime("Departure Time (HH:MM): ", s.departureTime);
    readTime("Return Time (HH:MM): ", s.returnTime);
    s.driverId = buses[busPos].driverId; fp = fopen(SCHEDULE_FILE, "a");
    if (fp == NULL) { printf("\nError: could not open %s\n", SCHEDULE_FILE);
        pressEnter(); return; }
    fprintf(fp, "%d %d %d %d %s %s %s\n", s.scheduleId, s.busNumber, s.routeId,
            s.driverId, s.pickupTime, s.departureTime, s.returnTime); fclose(fp);
    printf("\nSchedule %d added successfully!\n", s.scheduleId); pressEnter(); }
void viewSchedules(void) { Schedule list[MAX_SCHEDULES];
    int n = loadSchedules(list, MAX_SCHEDULES); printf("\n--- Bus Schedule ---\n");
    if (n == 0) printf("\nNo schedule found yet.\n"); else {
        printScheduleTable(list, n); printf("\nTotal schedules: %d\n", n); }
    pressEnter(); } void updateSchedule(void) { Schedule list[MAX_SCHEDULES];
    Bus buses[MAX_BUSES]; Route routes[MAX_ROUTES];
    int n = loadSchedules(list, MAX_SCHEDULES); int bn = loadBuses(buses, MAX_BUSES);
    int rn = loadRoutes(routes, MAX_ROUTES); int id, pos, busPos, newRoute;
    printf("\n--- Update Schedule ---\n"); if (n == 0) {
        printf("\nNo schedule found. Please add a schedule first.\n"); pressEnter();
        return; } printScheduleTable(list, n);
    id = readRange("\nEnter Schedule ID to update: ", 1, 9999);
    pos = findScheduleById(list, n, id); if (pos == -1) {
        printf("\nSchedule not found!\n"); pressEnter(); return; }
    printRouteTable(routes, rn); newRoute = readRange("\nNew Route ID: ", 1, 9999);
    if (findRoute(routes, rn, newRoute) == -1) { printf("\nRoute not found!\n");
        pressEnter(); return; } list[pos].routeId = newRoute;
    readTime("New Pickup Time (HH:MM): ", list[pos].pickupTime);
    readTime("New Departure Time (HH:MM): ", list[pos].departureTime);
    readTime("New Return Time (HH:MM): ", list[pos].returnTime);
    busPos = findBus(buses, bn, list[pos].busNumber); if (busPos != -1)
        list[pos].driverId = buses[busPos].driverId; if (saveSchedules(list, n))
        printf("\nSchedule %d updated successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteSchedule(void) { Schedule list[MAX_SCHEDULES];
    int n = loadSchedules(list, MAX_SCHEDULES); int id, pos, i; char confirm;
    printf("\n--- Delete Schedule ---\n"); if (n == 0) {
        printf("\nNo schedule found. Please add a schedule first.\n"); pressEnter();
        return; } printScheduleTable(list, n);
    id = readRange("\nEnter Schedule ID to delete: ", 1, 9999);
    pos = findScheduleById(list, n, id); if (pos == -1) {
        printf("\nSchedule not found!\n"); pressEnter(); return; }
    printf("Are you sure you want to delete schedule %d? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveSchedules(list, n)) printf("\nSchedule %d deleted successfully!\n", id);
    else printf("\nError: could not save changes.\n"); pressEnter(); }
void manageSchedules(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE SCHEDULES ==========\n\n");
        printf("1. Add Bus Schedule\n"); printf("2. View Bus Schedule\n");
        printf("3. Update Schedule\n"); printf("4. Delete Schedule\n");
        printf("5. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1: addSchedule();     break;
        case 2: viewSchedules();   break; case 3: updateSchedule();  break;
        case 4: deleteSchedule();  break; case 5: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 5); }
#define MAX_BOOKINGS 500
void routeLabel(Route routes[], int rn, int routeId, char *out) {
    char s1[MAX_PLACE], s2[MAX_PLACE]; int pos = findRoute(routes, rn, routeId);
    if (pos == -1) strcpy(out, "(route removed)"); else {
        spaced(routes[pos].startPoint, s1); spaced(routes[pos].destination, s2);
        sprintf(out, "%s to %s", s1, s2); } }
int loadBookings(Booking list[], int max) { FILE *fp = fopen(BOOKING_FILE, "r");
    int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %14s %d %d %d %d",
                             &list[n].bookingId, list[n].studentId, &list[n].routeId,
                             &list[n].busNumber, &list[n].seatNumber, &list[n].status) == 6)
        n++; fclose(fp); return n; }
int isSeatTaken(Booking list[], int n, int busNumber, int seat) { int i;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && list[i].busNumber == busNumber && list[i].seatNumber == seat)
            return 1; return 0; }
int countBooked(Booking list[], int n, int busNumber) { int i, count = 0;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && list[i].busNumber == busNumber) count++;
    return count; }
int findActiveBooking(Booking list[], int n, const char *studentId) { int i;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && strcmp(list[i].studentId, studentId) == 0)
            return i; return -1; }
void printSeatMap(Booking list[], int n, int busNumber, int capacity) { int seat;
    printf("\nSeat map for Bus %d  (XX = already booked)\n\n", busNumber);
    for (seat = 1; seat <= capacity; seat++) {
        if (isSeatTaken(list, n, busNumber, seat)) printf("[XX] "); else
            printf("[%2d] ", seat); if (seat % 4 == 0) printf("\n"); }
    printf("\n\nAvailable seats: %d of %d\n", capacity - countBooked(list, n, busNumber), capacity);
} void bookSeat(void) { Schedule sched[MAX_SCHEDULES]; Bus buses[MAX_BUSES];
    Booking bookings[MAX_BOOKINGS]; Route routes[MAX_ROUTES]; Booking b; FILE *fp;
    int sn = loadSchedules(sched, MAX_SCHEDULES);
    int bn = loadBuses(buses, MAX_BUSES); int rn = loadRoutes(routes, MAX_ROUTES);
    int n = loadBookings(bookings, MAX_BOOKINGS);
    int i, maxId = 0, active, spos, bpos, capacity; char confirm, label[100], t[20];
    printf("\n--- Book a Seat ---\n"); if (sn == 0) {
        printf("\nNo bus schedule is available yet. Please try later.\n");
        pressEnter(); return; } if (n >= MAX_BOOKINGS) {
        printf("\nBooking list is full!\n"); pressEnter(); return; }
    active = findActiveBooking(bookings, n, currentStudent.studentId);
    if (active != -1) {
        printf("\nYou already have an active booking (Bus %d, Seat %d).\n",
               bookings[active].busNumber, bookings[active].seatNumber);
        printf("Cancel it first if you want to book another seat.\n"); pressEnter();
        return; } printScheduleTable(sched, sn);
    b.busNumber = readRange("\nEnter Bus Number to book: ", 1, 9999);
    spos = findScheduleByBus(sched, sn, b.busNumber);
    bpos = findBus(buses, bn, b.busNumber); if (spos == -1 || bpos == -1) {
        printf("\nThis bus has no schedule. Choose a bus from the list.\n");
        pressEnter(); return; } capacity = buses[bpos].capacity;
    if (countBooked(bookings, n, b.busNumber) >= capacity) {
        printf("\nSorry, this bus is full!\n"); pressEnter(); return; }
    printSeatMap(bookings, n, b.busNumber, capacity); do {
        b.seatNumber = readRange("\nSelect Seat Number: ", 1, capacity);
        if (isSeatTaken(bookings, n, b.busNumber, b.seatNumber))
            printf("Seat %d is already booked! Choose another seat.\n", b.seatNumber);
    } while (isSeatTaken(bookings, n, b.busNumber, b.seatNumber));
    printf("Confirm booking Seat %d on Bus %d? (y/n): ", b.seatNumber, b.busNumber);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nBooking cancelled.\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) if (bookings[i].bookingId > maxId)
            maxId = bookings[i].bookingId; b.bookingId = maxId + 1;
    strcpy(b.studentId, currentStudent.studentId); b.routeId = sched[spos].routeId;
    b.status = 1; fp = fopen(BOOKING_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", BOOKING_FILE); pressEnter(); return; }
    fprintf(fp, "%d %s %d %d %d %d\n", b.bookingId, b.studentId, b.routeId,
            b.busNumber, b.seatNumber, b.status); fclose(fp);
    routeLabel(routes, rn, b.routeId, label);
    formatTime(sched[spos].departureTime, t);
    printf("\nYour seat has been booked successfully! (Bus %d, Seat %d)\n", b.busNumber, b.seatNumber);
    printf("-----------------------------\n");
    printf("Booking ID : %d\n", b.bookingId); printf("Route      : %s\n", label);
    printf("Bus        : %d\n", b.busNumber);
    printf("Seat       : %d\n", b.seatNumber); printf("Departure  : %s\n", t);
    printf("-----------------------------\n"); pressEnter(); }
void viewMyBookings(void) { Booking bookings[MAX_BOOKINGS]; Route routes[MAX_ROUTES];
    int n = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES); int i, count = 0; char label[100];
    printf("\n--- My Booking Details ---\n");
    printf("\n%-6s %-5s %-5s %-24s %-10s\n", "ID", "Bus", "Seat", "Route", "Status");
    printf("------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        if (strcmp(bookings[i].studentId, currentStudent.studentId) != 0) continue;
        routeLabel(routes, rn, bookings[i].routeId, label);
        printf("%-6d %-5d %-5d %-24.24s %-10s\n", bookings[i].bookingId,
               bookings[i].busNumber, bookings[i].seatNumber, label,
               bookings[i].status == 1 ? "Booked" : "Cancelled"); count++; }
    if (count == 0) printf("\nYou have no bookings yet.\n"); else
        printf("\nTotal bookings: %d\n", count); pressEnter(); }
int saveBookings(Booking list[], int n) { int i; FILE *fp = fopen(BOOKING_FILE, "w");
    if (fp == NULL) return 0; for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %d %d %d %d\n", list[i].bookingId, list[i].studentId,
                list[i].routeId, list[i].busNumber, list[i].seatNumber, list[i].status);
    fclose(fp); return 1; } void cancelBooking(void) {
    Booking bookings[MAX_BOOKINGS]; Route routes[MAX_ROUTES];
    int n = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES); int pos; char confirm, label[100];
    printf("\n--- Cancel Booking ---\n");
    pos = findActiveBooking(bookings, n, currentStudent.studentId); if (pos == -1) {
        printf("\nYou have no active booking to cancel.\n"); pressEnter(); return; }
    routeLabel(routes, rn, bookings[pos].routeId, label);
    printf("\nYour active booking:\n"); printf("-----------------------------\n");
    printf("Booking ID : %d\n", bookings[pos].bookingId);
    printf("Route      : %s\n", label);
    printf("Bus        : %d\n", bookings[pos].busNumber);
    printf("Seat       : %d\n", bookings[pos].seatNumber);
    printf("-----------------------------\n");
    printf("Are you sure you want to cancel this booking? (y/n): ");
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nCancellation aborted. Your booking is still active.\n");
        pressEnter(); return; } bookings[pos].status = 0;
    if (saveBookings(bookings, n)) {
        printf("\nYour booking has been cancelled. (Bus %d, Seat %d)\n", bookings[pos].busNumber, bookings[pos].seatNumber);
        printf("Seat %d on Bus %d is available for other students again.\n",
               bookings[pos].seatNumber, bookings[pos].busNumber); } else
        printf("\nError: could not save changes.\n"); pressEnter(); }
#define MAX_PAYMENTS 500
#define SEMESTER_FILE "semester.txt"
char currentSemester[MAX_SEM] = ""; void autoSemester(char *out) {
    time_t now = time(NULL); struct tm *t = localtime(&now);
    const char *name = (t->tm_mon < 4) ? "Spring" : (t->tm_mon < 8) ? "Summer" : "Fall";
    sprintf(out, "%s_%d", name, t->tm_year + 1900); } void loadSemester(void) {
    char buf[MAX_SEM]; FILE *fp = fopen(SEMESTER_FILE, "r");
    if (fp != NULL && fscanf(fp, "%19s", buf) == 1) strcpy(currentSemester, buf);
    else autoSemester(currentSemester); if (fp != NULL) fclose(fp); }
const char *semesterShown(const char *raw) { static char buf[MAX_SEM + 2];
    spaced(raw, buf); return buf; } int loadPayments(Payment list[], int max) {
    FILE *fp = fopen(PAYMENT_FILE, "r"); char line[200]; int n = 0, got;
    if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL) {
        got = sscanf(line, "%d %14s %d %f %d %11s %19s",
                     &list[n].paymentId, list[n].studentId, &list[n].routeId,
                     &list[n].amount, &list[n].status, list[n].date, list[n].semester);
        if (got == 6) strcpy(list[n].semester, "Legacy"); if (got >= 6) n++; }
    fclose(fp); return n; }
int findPayment(Payment list[], int n, const char *studentId, int routeId) { int i;
    (void)routeId; for (i = 0; i < n; i++)
        if (list[i].status == 1 && strcmp(list[i].studentId, studentId) == 0 &&
            strcmp(list[i].semester, currentSemester) == 0) return i; return -1; }
void printReceipt(Payment p, const char *label) {
    printf("\n==============================\n");
    printf("     PAYMENT RECEIPT (DEMO)\n");
    printf("==============================\n");
    printf("Receipt No : %d\n", p.paymentId);
    printf("Student ID : %s\n", p.studentId); printf("Name       : ");
    printName(currentStudent.name); printf("\n"); printf("Route      : %s\n", label);
    printf("Semester   : %s\n", semesterShown(p.semester));
    printf("Amount     : %.2f BDT\n", p.amount);
    printf("Status     : %s\n", p.status == 1 ? "PAID" : "UNPAID");
    printf("Date       : %s\n", p.date); printf("==============================\n");
} void semesterPayment(void) { Booking bookings[MAX_BOOKINGS];
    Route routes[MAX_ROUTES]; Payment payments[MAX_PAYMENTS]; Payment p; FILE *fp;
    int bn = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int pn = loadPayments(payments, MAX_PAYMENTS);
    int i, maxId = 0, active, rpos, paid; char confirm, label[100]; time_t now;
    printf("\n--- Semester Payment (Transport Card Fee) ---\n");
    printf("\nSemester     : %s\n", semesterShown(currentSemester));
    paid = findPayment(payments, pn, currentStudent.studentId, 0); if (paid != -1) {
        routeLabel(routes, rn, payments[paid].routeId, label);
        printf("Status       : Paid\n");
        printf("\nYou have already paid for this semester. Here is your receipt:\n");
        printReceipt(payments[paid], label); pressEnter(); return; }
    active = findActiveBooking(bookings, bn, currentStudent.studentId);
    if (active != -1) p.routeId = bookings[active].routeId; else {
        printf("\nYou have no seat booking. You can still pay and get a transport card.\n");
        if (rn == 0) { printf("\nNo route has been added yet. Please try later.\n");
            pressEnter(); return; }
        printf("Choose the route you will travel on (the fee depends on it):\n");
        printRouteTable(routes, rn);
        p.routeId = readRange("\nEnter Route ID: ", 1, 9999); }
    rpos = findRoute(routes, rn, p.routeId); if (rpos == -1) {
        printf("\nRoute not found! Please contact the admin.\n"); pressEnter();
        return; } p.amount = routes[rpos].semesterFee;
    routeLabel(routes, rn, p.routeId, label); printf("\nRoute        : %s\n", label);
    printf("Semester Fee : %.2f BDT\n", p.amount);
    printf("Status       : Unpaid (pending)\n");
    printf("\n(Demo only: no real money is charged.)\n");
    printf("Pay %.2f BDT now? (y/n): ", p.amount); scanf(" %c", &confirm);
    clearInputBuffer(); if (confirm != 'y' && confirm != 'Y') {
        printf("\nPayment not completed. Your status is still Unpaid.\n");
        pressEnter(); return; } for (i = 0; i < pn; i++)
        if (payments[i].paymentId > maxId) maxId = payments[i].paymentId;
    p.paymentId = maxId + 1; strcpy(p.studentId, currentStudent.studentId);
    p.status = 1; strcpy(p.semester, currentSemester); now = time(NULL);
    strftime(p.date, sizeof(p.date), "%Y-%m-%d", localtime(&now));
    fp = fopen(PAYMENT_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", PAYMENT_FILE); pressEnter(); return; }
    fprintf(fp, "%d %s %d %.2f %d %s %s\n", p.paymentId, p.studentId, p.routeId,
            p.amount, p.status, p.date, p.semester); fclose(fp);
    printf("\nPayment successful! (%.2f BDT, %s)\n", p.amount, semesterShown(p.semester));
    printReceipt(p, label);
    printf("\nYour transport card is now active (see option 13).\n"); pressEnter(); }
void printPaymentTable(Payment list[], int n, int showStudent) {
    Route routes[MAX_ROUTES]; int rn = loadRoutes(routes, MAX_ROUTES); int i;
    char label[100]; if (showStudent)
        printf("\n%-8s %-12s %-20s %-13s %-11s %-7s %-11s\n",
               "Receipt", "Student ID", "Route", "Semester", "Amount", "Status", "Date");
    else printf("\n%-8s %-20s %-13s %-11s %-7s %-11s\n",
               "Receipt", "Route", "Semester", "Amount", "Status", "Date");
    printf("-------------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { routeLabel(routes, rn, list[i].routeId, label);
        if (showStudent)
            printf("%-8d %-12s %-20.20s %-13.13s %-11.2f %-7s %-11s\n", list[i].paymentId,
                   list[i].studentId, label, semesterShown(list[i].semester), list[i].amount,
                   list[i].status == 1 ? "Paid" : "Unpaid", list[i].date); else
            printf("%-8d %-20.20s %-13.13s %-11.2f %-7s %-11s\n", list[i].paymentId, label,
                   semesterShown(list[i].semester), list[i].amount,
                   list[i].status == 1 ? "Paid" : "Unpaid", list[i].date); } }
void paymentHistory(void) { Payment all[MAX_PAYMENTS]; Payment mine[MAX_PAYMENTS];
    Route routes[MAX_ROUTES]; int n = loadPayments(all, MAX_PAYMENTS);
    int rn = loadRoutes(routes, MAX_ROUTES); int i, count = 0, receiptNo, found = -1;
    float total = 0; char label[100]; printf("\n--- Payment History ---\n");
    for (i = 0; i < n; i++)
        if (strcmp(all[i].studentId, currentStudent.studentId) == 0) {
            mine[count++] = all[i]; if (all[i].status == 1) total += all[i].amount; }
    if (count == 0) { printf("\nYou have no payment record yet.\n"); pressEnter();
        return; } printPaymentTable(mine, count, 0);
    printf("\nTotal payments: %d    Total paid: %.2f BDT\n", count, total);
    receiptNo = readRange("\nEnter Receipt No to view receipt (0 to go back): ", 0, 99999);
    if (receiptNo == 0) return; for (i = 0; i < count; i++)
        if (mine[i].paymentId == receiptNo) found = i; if (found == -1)
        printf("\nReceipt not found in your history.\n"); else {
        routeLabel(routes, rn, mine[found].routeId, label);
        printReceipt(mine[found], label); } pressEnter(); }
void viewAllPayments(void) { Payment list[MAX_PAYMENTS];
    int n = loadPayments(list, MAX_PAYMENTS); int i; float total = 0;
    printf("\n--- All Payments ---\n"); if (n == 0)
        printf("\nNo payment has been made yet.\n"); else {
        printPaymentTable(list, n, 1); for (i = 0; i < n; i++)
            if (list[i].status == 1) total += list[i].amount;
        printf("\nTotal payments: %d    Total collected: %.2f BDT\n", n, total); }
    pressEnter(); } void searchPayments(void) { Payment all[MAX_PAYMENTS];
    Payment found[MAX_PAYMENTS]; int n = loadPayments(all, MAX_PAYMENTS);
    int i, count = 0; char id[MAX_ID];
    printf("\n--- Search Payments by Student ID ---\n"); printf("Student ID: ");
    scanf("%14s", id); clearInputBuffer(); for (i = 0; i < n; i++)
        if (strcmp(all[i].studentId, id) == 0) found[count++] = all[i];
    if (count == 0) printf("\nNo payment found for student %s.\n", id); else
        printPaymentTable(found, count, 1); pressEnter(); }
void setCurrentSemester(void) { int term, year; FILE *fp;
    printf("\n--- Set Current Semester ---\n");
    printf("Current semester: %s\n\n", semesterShown(currentSemester));
    printf("1. Spring\n"); printf("2. Summer\n"); printf("3. Fall\n");
    printf("4. Automatic (from today's date)\n");
    term = readRange("\nChoose (1-4): ", 1, 4); if (term == 4) {
        remove(SEMESTER_FILE); loadSemester(); } else {
        year = readRange("Year (example 2026): ", 2020, 2100);
        sprintf(currentSemester, "%s_%d", term == 1 ? "Spring" : term == 2 ? "Summer" : "Fall", year);
        fp = fopen(SEMESTER_FILE, "w"); if (fp != NULL) {
            fprintf(fp, "%s\n", currentSemester); fclose(fp); } }
    printf("\nCurrent semester updated successfully: %s\n", semesterShown(currentSemester));
    printf("Students now see their semester fee as unpaid until they pay for it.\n");
    pressEnter(); } void managePayments(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE PAYMENTS ==========\n");
        printf("Current semester: %s\n\n", semesterShown(currentSemester));
        printf("1. View All Payments\n"); printf("2. Search by Student ID\n");
        printf("3. Set Current Semester\n"); printf("4. Back to Admin Panel\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: viewAllPayments();    break; case 2: searchPayments();     break;
        case 3: setCurrentSemester(); break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); }
#define MAX_DRIVERS 50
int loadDrivers(Driver list[], int max) { FILE *fp = fopen(DRIVER_FILE, "r");
    int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %49s %14s %19s", &list[n].driverId, list[n].name,
                             list[n].phone, list[n].password) == 4) {
        list[n].busNumber = 0; list[n].routeId = 0; n++; } fclose(fp); return n; }
int saveDrivers(Driver list[], int n) { int i; FILE *fp = fopen(DRIVER_FILE, "w");
    if (fp == NULL) return 0; for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %s %s\n", list[i].driverId, list[i].name,
                list[i].phone, list[i].password); fclose(fp); return 1; }
int findDriver(Driver list[], int n, int driverId) { int i; for (i = 0; i < n; i++)
        if (list[i].driverId == driverId) return i; return -1; }
int driverExists(int driverId) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS);
    return findDriver(list, n, driverId) != -1; }
void getDriverAssignment(int driverId, int *busNumber, int *routeId) {
    Bus buses[MAX_BUSES]; Schedule sched[MAX_SCHEDULES];
    int bn = loadBuses(buses, MAX_BUSES);
    int sn = loadSchedules(sched, MAX_SCHEDULES); int i, sp; *busNumber = 0;
    *routeId = 0; for (i = 0; i < bn; i++) if (buses[i].driverId == driverId) {
            *busNumber = buses[i].busNumber;
            sp = findScheduleByBus(sched, sn, buses[i].busNumber); if (sp != -1)
                *routeId = sched[sp].routeId; break; } }
void readPhone(const char *prompt, char *dest) { char t[MAX_PHONE]; while (1) {
        printf("%s", prompt); if (scanf("%14s", t) != 1) {
            strcpy(dest, "00000000000"); return; } clearInputBuffer();
        if (isValidPhone(t)) break;
        printf("Invalid phone number! It must be 11 digits.\n"); } strcpy(dest, t); }
void readPassword(const char *prompt, char *dest) { char t[MAX_PASS]; while (1) {
        printf("%s", prompt); if (scanf("%19s", t) != 1) { strcpy(dest, "0000");
            return; } clearInputBuffer(); if (strlen(t) >= 4) break;
        printf("Password too short! Minimum 4 characters.\n"); } strcpy(dest, t); }
void printDriverTable(Driver list[], int n) { Route routes[MAX_ROUTES];
    int rn = loadRoutes(routes, MAX_ROUTES); int i, bus, route;
    char name[MAX_NAME], busStr[12], label[100];
    printf("\n%-4s %-20s %-13s %-6s %-22s\n", "ID", "Name", "Phone", "Bus", "Route");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { getDriverAssignment(list[i].driverId, &bus, &route);
        spaced(list[i].name, name); if (bus == 0) strcpy(busStr, "-"); else
            sprintf(busStr, "%d", bus); if (route == 0) strcpy(label, "-"); else
            routeLabel(routes, rn, route, label);
        printf("%-4d %-20.20s %-13s %-6s %-22.22s\n", list[i].driverId, name,
               list[i].phone, busStr, label); } } void addDriver(void) {
    Driver list[MAX_DRIVERS]; Driver d; FILE *fp;
    int n = loadDrivers(list, MAX_DRIVERS); int i, maxId = 0;
    printf("\n--- Driver Registration ---\n"); if (n >= MAX_DRIVERS) {
        printf("Driver list is full!\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) if (list[i].driverId > maxId) maxId = list[i].driverId;
    d.driverId = maxId + 1; printf("Driver ID will be: %d\n", d.driverId);
    readWord("Driver Name: ", d.name, MAX_NAME);
    readPhone("Phone (11 digits): ", d.phone);
    readPassword("Password (min 4 characters): ", d.password);
    fp = fopen(DRIVER_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", DRIVER_FILE); pressEnter(); return; }
    fprintf(fp, "%d %s %s %s\n", d.driverId, d.name, d.phone, d.password);
    fclose(fp); printf("\nDriver %d added successfully!\n", d.driverId);
    printf("Use this Driver ID in Manage Buses to assign the driver to a bus.\n");
    pressEnter(); } void viewDrivers(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); printf("\n--- All Drivers ---\n");
    if (n == 0) printf("\nNo driver found. Please add a driver first.\n"); else {
        printDriverTable(list, n); printf("\nTotal drivers: %d\n", n); }
    pressEnter(); } void updateDriver(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); int id, pos;
    printf("\n--- Update Driver ---\n"); if (n == 0) {
        printf("\nNo driver found. Please add a driver first.\n"); pressEnter();
        return; } printDriverTable(list, n);
    id = readRange("\nEnter Driver ID to update: ", 1, 9999);
    pos = findDriver(list, n, id); if (pos == -1) { printf("\nDriver not found!\n");
        pressEnter(); return; }
    readWord("New Driver Name: ", list[pos].name, MAX_NAME);
    readPhone("New Phone (11 digits): ", list[pos].phone);
    readPassword("New Password (min 4 characters): ", list[pos].password);
    if (saveDrivers(list, n)) printf("\nDriver %d updated successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteDriver(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); int id, pos, i, bus, route; char confirm;
    printf("\n--- Delete Driver ---\n"); if (n == 0) {
        printf("\nNo driver found. Please add a driver first.\n"); pressEnter();
        return; } printDriverTable(list, n);
    id = readRange("\nEnter Driver ID to delete: ", 1, 9999);
    pos = findDriver(list, n, id); if (pos == -1) { printf("\nDriver not found!\n");
        pressEnter(); return; } getDriverAssignment(id, &bus, &route); if (bus != 0)
    { printf("\nThis driver is still assigned to Bus %d!\n", bus);
        printf("Change the bus's driver first (Manage Buses -> Update), then delete.\n");
        pressEnter(); return; }
    printf("Are you sure you want to delete driver %d? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveDrivers(list, n)) printf("\nDriver %d deleted successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void adminResetDriverPassword(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); int id, pos;
    printf("\n--- Reset Driver Password ---\n"); if (n == 0) {
        printf("\nNo driver found. Please add a driver first.\n"); pressEnter();
        return; } printDriverTable(list, n);
    id = readRange("\nEnter Driver ID: ", 1, 9999); pos = findDriver(list, n, id);
    if (pos == -1) { printf("\nDriver not found!\n"); pressEnter(); return; }
    readPassword("Temporary Password (min 4 characters): ", list[pos].password);
    if (saveDrivers(list, n)) { printf("\nPassword reset for driver %d.\n", id);
        printf("Tell the driver to change it in Driver Panel -> My Profile.\n"); }
    else printf("\nError: could not save changes.\n"); pressEnter(); }
void manageDrivers(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE DRIVERS ==========\n\n");
        printf("1. Add New Driver\n"); printf("2. View All Drivers\n");
        printf("3. Update Driver\n"); printf("4. Delete Driver\n");
        printf("5. Reset Driver Password\n"); printf("6. Back to Admin Panel\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: addDriver();                break;
        case 2: viewDrivers();              break;
        case 3: updateDriver();             break;
        case 4: deleteDriver();             break;
        case 5: adminResetDriverPassword(); break; case 6: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 6); }
#define MAX_STUDENTS 500
int loadStudents(Student list[], int max) { FILE *fp = fopen(STUDENT_FILE, "r");
    char line[200]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (parseStudentLine(line, &list[n])) n++; fclose(fp); return n; }
int saveStudents(Student list[], int n) { int i; FILE *fp = fopen(STUDENT_FILE, "w");
    if (fp == NULL) return 0; for (i = 0; i < n; i++)
        fprintf(fp, "%s %s %s %s %s %s\n", list[i].studentId, list[i].name,
                list[i].department, list[i].phone, list[i].password, list[i].gender);
    fclose(fp); return 1; } void forgotPassword(void) { Student list[MAX_STUDENTS];
    int n = loadStudents(list, MAX_STUDENTS);
    int i, pos = -1, attempts, verified = 0;
    char id[MAX_ID], phone[MAX_PHONE], newPass[MAX_PASS], confirmPass[MAX_PASS];
    printf("\n--- Forgot Password ---\n"); if (isLoggedIn) {
        printf("\nYou are logged in. Go back to the Main Menu to log out first.\n");
        pressEnter(); return; } if (n == 0) {
        printf("\nNo student is registered yet.\n"); pressEnter(); return; }
    printf("Student ID: "); scanf("%14s", id); clearInputBuffer();
    for (i = 0; i < n; i++) if (strcmp(list[i].studentId, id) == 0) pos = i;
    if (pos == -1) { printf("\nNo student found with this ID.\n"); pressEnter();
        return; }
    printf("\nTo verify it is you, enter the phone number you registered with.\n");
    for (attempts = 1; attempts <= 3 && !verified; attempts++) {
        printf("Registered Phone (attempt %d of 3): ", attempts);
        scanf("%14s", phone); clearInputBuffer();
        if (strcmp(list[pos].phone, phone) == 0) verified = 1; else
            printf("Phone number does not match.\n"); } if (!verified) {
        printf("\nToo many wrong attempts. Please contact the admin.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(list[pos].password, newPass);
    setActor("GUEST (student %s)", id); if (saveStudents(list, n))
        printf("\nPassword changed successfully! You can now login with the new password.\n");
    else printf("\nError: could not save the new password.\n"); setActor("GUEST");
    pressEnter(); }
#define MAX_COMPLAINTS 200
void readLine(const char *prompt, char *dest, int size) { char buf[300];
    char *start, *end; while (1) { printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) { strcpy(dest, "(no message)");
            return; } if (strchr(buf, '\n') == NULL) clearInputBuffer();
        buf[strcspn(buf, "\n")] = '\0'; start = buf; while (*start == ' ') start++;
        end = start + strlen(start); while (end > start && end[-1] == ' ') end--;
        *end = '\0'; if (strlen(start) == 0) { printf("This cannot be empty!\n");
            continue; } if ((int)strlen(start) >= size) {
            printf("Too long! Maximum %d characters.\n", size - 1); continue; }
        strcpy(dest, start); for (end = dest; *end != '\0'; end++) if (*end == '|')
                *end = '/'; return; } } int loadComplaints(Complaint list[], int max)
{ FILE *fp = fopen(COMPLAINT_FILE, "r"); char line[400]; int n = 0; if (fp == NULL)
        return 0; while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%14[^|]|%49[^|]|%d|%199[^\n]", &list[n].complaintId,
                   list[n].studentId, list[n].type, &list[n].status, list[n].message) == 5)
            n++; fclose(fp); return n; } int saveComplaints(Complaint list[], int n)
{ int i; FILE *fp = fopen(COMPLAINT_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%s|%s|%d|%s\n", list[i].complaintId, list[i].studentId,
                list[i].type, list[i].status, list[i].message); fclose(fp); return 1;
} int findComplaint(Complaint list[], int n, int id) { int i; for (i = 0; i < n; i++)
        if (list[i].complaintId == id) return i; return -1; }
#define MAX_COMMENTS 300
int loadComments(Comment list[], int max) { FILE *fp = fopen(COMMENT_FILE, "r");
    char line[400]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%d|%7[^|]|%19[^|]|%199[^\n]", &list[n].commentId, &list[n].complaintId,
                   list[n].role, list[n].date, list[n].text) == 5) n++; fclose(fp);
    return n; } void addComment(int complaintId, const char *role, const char *text)
{ Comment list[MAX_COMMENTS]; int n = loadComments(list, MAX_COMMENTS);
    int i, maxId = 0; char date[20]; time_t now = time(NULL); FILE *fp;
    for (i = 0; i < n; i++) if (list[i].commentId > maxId) maxId = list[i].commentId;
    strftime(date, sizeof(date), "%Y-%m-%d %H:%M", localtime(&now));
    fp = fopen(COMMENT_FILE, "a"); if (fp == NULL) return;
    fprintf(fp, "%d|%d|%s|%s|%s\n", maxId + 1, complaintId, role, date, text);
    fclose(fp); } int countComments(Comment list[], int n, int complaintId) {
    int i, count = 0; for (i = 0; i < n; i++) if (list[i].complaintId == complaintId)
            count++; return count; }
int countAdminComments(Comment list[], int n, int complaintId) { int i, count = 0;
    for (i = 0; i < n; i++)
        if (list[i].complaintId == complaintId && strcmp(list[i].role, "ADMIN") == 0)
            count++; return count; }
void printCommentsOf(Comment list[], int n, int complaintId) { int i;
    for (i = 0; i < n; i++) if (list[i].complaintId == complaintId)
            printf("   > [%s, %s] %s\n", list[i].role, list[i].date, list[i].text); }
void deleteCommentsOf(int complaintId) { Comment list[MAX_COMMENTS];
    int n = loadComments(list, MAX_COMMENTS); int i;
    FILE *fp = fopen(COMMENT_FILE, "w"); if (fp == NULL) return;
    for (i = 0; i < n; i++) if (list[i].complaintId != complaintId)
            fprintf(fp, "%d|%d|%s|%s|%s\n", list[i].commentId, list[i].complaintId,
                    list[i].role, list[i].date, list[i].text); fclose(fp); }
void printComplaints(Complaint list[], int n, int showStudent) {
    Comment cm[MAX_COMMENTS]; int cn = loadComments(cm, MAX_COMMENTS); int i, count;
    char type[MAX_NAME]; for (i = 0; i < n; i++) { spaced(list[i].type, type);
        printf("\n[ID %d] ", list[i].complaintId); if (showStudent)
            printf("Student: %s | ", list[i].studentId);
        printf("Type: %s | Status: %s\n", type, list[i].status == 1 ? "Resolved" : "Pending");
        printf("   \"%s\"\n", list[i].message);
        count = countComments(cm, cn, list[i].complaintId); if (count > 0) {
            if (showStudent)
                printf("   Comments: %d (open \"View Complaint & Comments\" to read)\n", count);
            else printCommentsOf(cm, cn, list[i].complaintId); } } }
void submitComplaint(void) { Complaint list[MAX_COMPLAINTS]; Complaint c; FILE *fp;
    int n = loadComplaints(list, MAX_COMPLAINTS); int i, maxId = 0, choice;
    const char *types[5] = {"Bus_Delay", "Driver_Behaviour", "Seat_Problem",
                            "Transportation_Problem", "Other_Issue"};
    printf("\n--- Submit Complaint ---\n\n"); if (n >= MAX_COMPLAINTS) {
        printf("Complaint list is full! Please try later.\n"); pressEnter(); return;
    } printf("1. Bus Delay\n"); printf("2. Driver Behaviour\n");
    printf("3. Seat Problem\n"); printf("4. Transportation Problem\n");
    printf("5. Other Issue\n");
    choice = readRange("\nChoose complaint type (1-5): ", 1, 5);
    readLine("Describe your complaint: ", c.message, MAX_TEXT);
    for (i = 0; i < n; i++) if (list[i].complaintId > maxId)
            maxId = list[i].complaintId; c.complaintId = maxId + 1;
    strcpy(c.studentId, currentStudent.studentId); strcpy(c.type, types[choice - 1]);
    c.status = 0; fp = fopen(COMPLAINT_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", COMPLAINT_FILE); pressEnter(); return;
    }
    fprintf(fp, "%d|%s|%s|%d|%s\n", c.complaintId, c.studentId, c.type, c.status, c.message);
    fclose(fp);
    printf("\nYour complaint has been submitted. Complaint ID: %d\n", c.complaintId);
    pressEnter(); } void viewMyComplaints(void) { Complaint all[MAX_COMPLAINTS];
    Complaint mine[MAX_COMPLAINTS]; int n = loadComplaints(all, MAX_COMPLAINTS);
    int i, count = 0; printf("\n--- My Complaints ---\n"); for (i = 0; i < n; i++)
        if (strcmp(all[i].studentId, currentStudent.studentId) == 0)
            mine[count++] = all[i]; if (count == 0)
        printf("\nYou have not submitted any complaint.\n"); else {
        printComplaints(mine, count, 0); printf("\nTotal complaints: %d\n", count); }
    pressEnter(); } void replyToComplaint(void) { Complaint all[MAX_COMPLAINTS];
    Complaint mine[MAX_COMPLAINTS]; int n = loadComplaints(all, MAX_COMPLAINTS);
    int i, count = 0, id, pos; char text[MAX_TEXT];
    printf("\n--- Reply to a Complaint ---\n"); for (i = 0; i < n; i++)
        if (strcmp(all[i].studentId, currentStudent.studentId) == 0)
            mine[count++] = all[i]; if (count == 0) {
        printf("\nYou have not submitted any complaint.\n"); pressEnter(); return; }
    printComplaints(mine, count, 0);
    id = readRange("\nEnter the Complaint ID to reply to: ", 1, 99999);
    pos = findComplaint(mine, count, id); if (pos == -1) {
        printf("\nComplaint not found in your list!\n"); pressEnter(); return; }
    readLine("Your reply: ", text, MAX_TEXT); addComment(id, "STUDENT", text);
    printf("\nYour reply has been submitted.\n"); pressEnter(); }
void studentComplaintMenu(void) { int choice; do { clearScreen();
        printf("\n========== COMPLAINTS ==========\n\n");
        printf("1. Submit a Complaint\n");
        printf("2. View My Complaints (with admin comments)\n");
        printf("3. Reply to a Complaint\n"); printf("4. Back\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: submitComplaint();    break; case 2: viewMyComplaints();   break;
        case 3: replyToComplaint();   break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); } void viewAllComplaints(void) {
    Complaint list[MAX_COMPLAINTS]; int n = loadComplaints(list, MAX_COMPLAINTS);
    int i, pending = 0; printf("\n--- All Complaints ---\n"); if (n == 0)
        printf("\nNo complaint has been submitted yet.\n"); else {
        printComplaints(list, n, 1); for (i = 0; i < n; i++) if (list[i].status == 0)
                pending++;
        printf("\nTotal: %d    Pending: %d    Resolved: %d\n", n, pending, n - pending);
    } pressEnter(); } void resolveComplaint(void) { Complaint list[MAX_COMPLAINTS];
    int n = loadComplaints(list, MAX_COMPLAINTS); int id, pos;
    printf("\n--- Mark Complaint as Resolved ---\n"); if (n == 0) {
        printf("\nNo complaint has been submitted yet.\n"); pressEnter(); return; }
    printComplaints(list, n, 1);
    id = readRange("\nEnter Complaint ID to mark as resolved: ", 1, 99999);
    pos = findComplaint(list, n, id); if (pos == -1)
        printf("\nComplaint not found!\n"); else if (list[pos].status == 1)
        printf("\nThis complaint is already resolved.\n"); else {
        list[pos].status = 1; if (saveComplaints(list, n))
            printf("\nComplaint %d marked as resolved.\n", id); else
            printf("\nError: could not save changes.\n"); } pressEnter(); }
void deleteComplaint(void) { Complaint list[MAX_COMPLAINTS];
    int n = loadComplaints(list, MAX_COMPLAINTS); int id, pos, i; char confirm;
    printf("\n--- Delete Complaint ---\n"); if (n == 0) {
        printf("\nNo complaint has been submitted yet.\n"); pressEnter(); return; }
    printComplaints(list, n, 1);
    id = readRange("\nEnter Complaint ID to delete: ", 1, 99999);
    pos = findComplaint(list, n, id); if (pos == -1) {
        printf("\nComplaint not found!\n"); pressEnter(); return; }
    printf("Are you sure you want to delete complaint %d? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveComplaints(list, n)) { deleteCommentsOf(id);
        printf("\nComplaint %d deleted successfully!\n", id); } else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void viewComplaintThread(void) { Complaint list[MAX_COMPLAINTS];
    Comment cm[MAX_COMMENTS]; int n = loadComplaints(list, MAX_COMPLAINTS);
    int cn = loadComments(cm, MAX_COMMENTS); int id, pos; char type[MAX_NAME];
    printf("\n--- Complaint & Comments ---\n"); if (n == 0) {
        printf("\nNo complaint has been submitted yet.\n"); pressEnter(); return; }
    printComplaints(list, n, 1); id = readRange("\nEnter Complaint ID: ", 1, 99999);
    pos = findComplaint(list, n, id); if (pos == -1) {
        printf("\nComplaint not found!\n"); pressEnter(); return; }
    spaced(list[pos].type, type);
    printf("\n[ID %d] Student: %s | Type: %s | Status: %s\n", list[pos].complaintId,
           list[pos].studentId, type, list[pos].status == 1 ? "Resolved" : "Pending");
    printf("   \"%s\"\n\n", list[pos].message); if (countComments(cm, cn, id) == 0)
        printf("No comments yet.\n"); else printCommentsOf(cm, cn, id); pressEnter();
} void addAdminComment(void) { Complaint list[MAX_COMPLAINTS];
    int n = loadComplaints(list, MAX_COMPLAINTS); int id, pos;
    char text[MAX_TEXT], confirm; printf("\n--- Add Comment ---\n"); if (n == 0) {
        printf("\nNo complaint has been submitted yet.\n"); pressEnter(); return; }
    printComplaints(list, n, 1);
    id = readRange("\nEnter Complaint ID to comment on: ", 1, 99999);
    pos = findComplaint(list, n, id); if (pos == -1) {
        printf("\nComplaint not found!\n"); pressEnter(); return; }
    readLine("Your comment: ", text, MAX_TEXT); addComment(id, "ADMIN", text);
    printf("\nComment submitted successfully on complaint %d.\n", id);
    if (list[pos].status == 0) {
        printf("Mark this complaint as resolved too? (y/n): ");
        scanf(" %c", &confirm); clearInputBuffer();
        if (confirm == 'y' || confirm == 'Y') { list[pos].status = 1;
            if (saveComplaints(list, n))
                printf("\nComplaint %d marked as resolved.\n", id); else
                printf("\nError: could not save changes.\n"); } } pressEnter(); }
void manageComplaints(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE COMPLAINTS ==========\n\n");
        printf("1. View All Complaints\n"); printf("2. View Complaint & Comments\n");
        printf("3. Add Comment to a Complaint\n");
        printf("4. Mark Complaint as Resolved\n"); printf("5. Delete Complaint\n");
        printf("6. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1: viewAllComplaints();    break;
        case 2: viewComplaintThread();  break; case 3: addAdminComment();      break;
        case 4: resolveComplaint();     break; case 5: deleteComplaint();      break;
        case 6: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 6); } int saveCurrentStudent(void) {
    Student list[MAX_STUDENTS]; int n = loadStudents(list, MAX_STUDENTS); int i;
    for (i = 0; i < n; i++)
        if (strcmp(list[i].studentId, currentStudent.studentId) == 0) {
            list[i] = currentStudent; return saveStudents(list, n); } return 0; }
void updateProfileField(int field) { Student old = currentStudent;
    printf("\n--- Update Profile ---\n");
    printf("(Student ID cannot be changed.)\n\n"); if (field == 1)
        readWord("New Name: ", currentStudent.name, MAX_NAME); else if (field == 2)
        readWord("New Department: ", currentStudent.department, MAX_DEPT);
    else if (field == 3) readPhone("New Phone (11 digits): ", currentStudent.phone);
    else chooseGender(currentStudent.gender); if (saveCurrentStudent())
        printf("\nProfile updated successfully!\n"); else { currentStudent = old;
        printf("\nError: could not save changes.\n"); } pressEnter(); }
void changePassword(void) {
    char current[MAX_PASS], newPass[MAX_PASS], confirmPass[MAX_PASS];
    char oldPass[MAX_PASS]; printf("\n--- Change Password ---\n");
    printf("Current Password: "); scanf("%19s", current); clearInputBuffer();
    if (strcmp(current, currentStudent.password) != 0) {
        printf("\nWrong current password. Password was not changed.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(oldPass, currentStudent.password);
    strcpy(currentStudent.password, newPass); if (saveCurrentStudent())
        printf("\nPassword changed successfully!\n"); else {
        strcpy(currentStudent.password, oldPass);
        printf("\nError: could not save the new password.\n"); } pressEnter(); }
void studentProfileMenu(void) { int choice; do { clearScreen();
        printf("\n========== MY PROFILE ==========\n\n");
        printf("1. View Profile\n"); printf("2. Update Name\n");
        printf("3. Update Department\n"); printf("4. Update Phone Number\n");
        printf("5. Update Gender\n"); printf("6. Change Password\n");
        printf("7. Back\n"); printf("\nEnter Your Choice: "); choice = readInt();
        switch (choice) { case 1: viewProfile();            break;
        case 2: updateProfileField(1);    break;
        case 3: updateProfileField(2);    break;
        case 4: updateProfileField(3);    break;
        case 5: updateProfileField(4);    break;
        case 6: changePassword();         break; case 7: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 7); }
#define MAX_NOTES 20
#define MSG_LEN   200
void addNote(char notes[][MSG_LEN], int *count, const char *text) {
    if (*count < MAX_NOTES) { strncpy(notes[*count], text, MSG_LEN - 1);
        notes[*count][MSG_LEN - 1] = '\0'; (*count)++; } }
int buildNotifications(char notes[][MSG_LEN]) { Booking bookings[MAX_BOOKINGS];
    Schedule sched[MAX_SCHEDULES]; Route routes[MAX_ROUTES];
    Payment payments[MAX_PAYMENTS]; Complaint comps[MAX_COMPLAINTS];
    Comment cm[MAX_COMMENTS]; int mn = loadComments(cm, MAX_COMMENTS); int replies;
    Issue issues[MAX_ISSUES]; int issueCount = loadIssues(issues, MAX_ISSUES);
    char shownType[30]; int kn = loadBookings(bookings, MAX_BOOKINGS);
    int sn = loadSchedules(sched, MAX_SCHEDULES);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int pn = loadPayments(payments, MAX_PAYMENTS);
    int cn = loadComplaints(comps, MAX_COMPLAINTS);
    int count = 0, i, active, sp, rp, paid;
    char buf[300], label[100], dep[20], pick[20], type[MAX_NAME];
    const char *id = currentStudent.studentId;
    active = findActiveBooking(bookings, kn, id); if (active != -1) {
        routeLabel(routes, rn, bookings[active].routeId, label);
        snprintf(buf, sizeof(buf), "Your seat has been booked successfully: Bus %d, Seat %d (%s).",
                 bookings[active].busNumber, bookings[active].seatNumber, label);
        addNote(notes, &count, buf);
        sp = findScheduleByBus(sched, sn, bookings[active].busNumber); if (sp != -1)
        { formatTime(sched[sp].departureTime, dep);
            formatTime(sched[sp].pickupTime, pick);
            snprintf(buf, sizeof(buf), "Your bus will depart at %s (pickup at %s).", dep, pick);
            addNote(notes, &count, buf); }
        rp = findRoute(routes, rn, bookings[active].routeId); if (rp == -1)
            addNote(notes, &count, "Your route has been removed by the admin. Please cancel and book again.");
        else { paid = findPayment(payments, pn, id, bookings[active].routeId);
            if (paid != -1)
                snprintf(buf, sizeof(buf), "Your %s semester payment of %.2f BDT has been received (Receipt No %d).",
                         semesterShown(currentSemester), payments[paid].amount, payments[paid].paymentId);
            else
                snprintf(buf, sizeof(buf), "Your %s semester payment is pending: %.2f BDT is due for your route.",
                         semesterShown(currentSemester), routes[rp].semesterFee);
            addNote(notes, &count, buf); } for (i = 0; i < issueCount; i++)
            if (issues[i].status == 0 && issues[i].busNumber == bookings[active].busNumber)
            { spaced(issues[i].type, shownType);
                snprintf(buf, sizeof(buf), "Notice for your bus (%d): %s - %s",
                         issues[i].busNumber, shownType, issues[i].text);
                addNote(notes, &count, buf); } } else {
        addNote(notes, &count, "You have no active seat booking. Book a seat to choose your route.");
        paid = findPayment(payments, pn, id, 0); if (paid != -1) {
            snprintf(buf, sizeof(buf), "Your %s transport card is active: the semester fee (%.2f BDT) is paid, no seat is needed.",
                     semesterShown(currentSemester), payments[paid].amount);
            addNote(notes, &count, buf); } } for (i = 0; i < kn; i++)
        if (bookings[i].status == 0 && strcmp(bookings[i].studentId, id) == 0) {
            snprintf(buf, sizeof(buf), "Your booking for Bus %d, Seat %d has been cancelled.",
                     bookings[i].busNumber, bookings[i].seatNumber);
            addNote(notes, &count, buf); } for (i = 0; i < cn; i++)
        if (strcmp(comps[i].studentId, id) == 0) { spaced(comps[i].type, type);
            if (comps[i].status == 1)
                snprintf(buf, sizeof(buf), "Your complaint #%d (%s) has been resolved.",
                         comps[i].complaintId, type); else
                snprintf(buf, sizeof(buf), "Your complaint #%d (%s) is still pending.",
                         comps[i].complaintId, type); addNote(notes, &count, buf);
            replies = countAdminComments(cm, mn, comps[i].complaintId);
            if (replies > 0) {
                snprintf(buf, sizeof(buf), "The admin has commented on your complaint #%d (%d comment(s)). Open Complaints to read.",
                         comps[i].complaintId, replies); addNote(notes, &count, buf);
            } } return count; } int countNotifications(void) {
    char notes[MAX_NOTES][MSG_LEN]; return buildNotifications(notes); }
void viewNotifications(void) { char notes[MAX_NOTES][MSG_LEN];
    int n = buildNotifications(notes); int i;
    printf("\n========== NOTIFICATIONS ==========\n\n"); if (n == 0)
        printf("No notifications.\n"); for (i = 0; i < n; i++)
        printf("%2d. %s\n", i + 1, notes[i]); pressEnter(); }
void cardNumber(int paymentId, char *out) { sprintf(out, "TC%04d", paymentId); }
void viewTransportCard(void) { Booking bookings[MAX_BOOKINGS];
    Payment pays[MAX_PAYMENTS]; Route routes[MAX_ROUTES];
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int pn = loadPayments(pays, MAX_PAYMENTS);
    int rn = loadRoutes(routes, MAX_ROUTES); int active, paid;
    char no[12], line[160], label[100], name[MAX_NAME];
    printf("\n========== MY TRANSPORT CARD ==========\n\n");
    paid = findPayment(pays, pn, currentStudent.studentId, 0); if (paid == -1) {
        printf("Your transport card is not active yet.\n");
        printf("Pay the %s semester fee first (Semester Payment).\n", semesterShown(currentSemester));
        printf("A seat booking is not needed to get the card.\n"); pressEnter();
        return; } active = findActiveBooking(bookings, kn, currentStudent.studentId);
    cardNumber(pays[paid].paymentId, no);
    routeLabel(routes, rn, pays[paid].routeId, label);
    spaced(currentStudent.name, name);
    printf("+------------------------------------------+\n");
    printf("|            DIU TRANSPORT CARD            |\n");
    printf("+------------------------------------------+\n");
    sprintf(line, "Card No     : %s", no); printf("| %-40.40s |\n", line);
    sprintf(line, "Name        : %s", name); printf("| %-40.40s |\n", line);
    sprintf(line, "Student ID  : %s", currentStudent.studentId);
    printf("| %-40.40s |\n", line); sprintf(line, "Route       : %s", label);
    printf("| %-40.40s |\n", line); if (active != -1)
        sprintf(line, "Bus / Seat  : %d / %d", bookings[active].busNumber, bookings[active].seatNumber);
    else sprintf(line, "Bus / Seat  : no seat booked");
    printf("| %-40.40s |\n", line);
    sprintf(line, "Semester    : %s", semesterShown(currentSemester));
    printf("| %-40.40s |\n", line);
    printf("| %-40s |\n", "Status      : ACTIVE (fee paid)");
    printf("+------------------------------------------+\n");
    printf("\nShow this card (or the Card No) to the bus volunteer.\n");
    pressEnter(); } void studentPanel(void) { int choice; do { clearScreen();
        printf("\n========== STUDENT PANEL ==========\n"); if (isLoggedIn) {
            printf("Logged in as: "); printName(currentStudent.name);
            printf(" (%s)\n", currentStudent.studentId);
            printf("Notifications: %d (option 13)\n", countNotifications()); }
        printf("\n"); printf("1. Student Registration\n");
        printf("2. Student Login\n"); printf("3. Forgot Password\n");
        printf("4. My Profile (View / Update)\n"); printf("5. View Bus Routes\n");
        printf("6. View Bus Schedule\n"); printf("7. Book a Seat\n");
        printf("8. Cancel Booking\n"); printf("9. View Booking Details\n");
        printf("10. Semester Payment\n"); printf("11. Payment History\n");
        printf("12. Complaints\n"); printf("13. My Transport Card\n");
        printf("14. View Notifications\n");
        printf("15. Create Picnic / Special Trip\n");
        printf("16. Apply for Picnic Bus\n");
        printf("17. My Picnic Bus Applications\n");
        printf("18. Back to Main Menu\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1:  registerStudent();  break;
        case 2:  loginStudent();     break; case 3:  forgotPassword();   break;
        case 4:  if (requireLogin()) studentProfileMenu();               break;
        case 5:  if (requireLogin()) viewRoutes();                       break;
        case 6:  if (requireLogin()) viewSchedules();                    break;
        case 7:  if (requireLogin()) bookSeat();                         break;
        case 8:  if (requireLogin()) cancelBooking();                    break;
        case 9:  if (requireLogin()) viewMyBookings();                   break;
        case 10: if (requireLogin()) semesterPayment();                  break;
        case 11: if (requireLogin()) paymentHistory();                   break;
        case 12: if (requireLogin()) studentComplaintMenu();             break;
        case 13: if (requireLogin()) viewTransportCard();                 break;
        case 14: if (requireLogin()) viewNotifications();                break;
        case 15: if (requireLogin()) createPicnicTrip("STUDENT", currentStudent.studentId); break;
        case 16: if (requireLogin()) requestPicnicReservation("STUDENT", currentStudent.studentId); break;
        case 17: if (requireLogin()) myPicnicReservations("STUDENT", currentStudent.studentId); break;
        case 18: if (isLoggedIn) { logActivity("Logged out"); setActor("GUEST"); }
                 isLoggedIn = 0; break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 18); } Driver currentDriver; int isDriverLoggedIn = 0;
void loginDriver(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); int id, pos; char pass[MAX_PASS];
    if (isDriverLoggedIn) { printf("\nYou are already logged in as ");
        printName(currentDriver.name); printf(".\n"); pressEnter(); return; }
    printf("\n--- Driver Login ---\n"); if (n == 0) {
        printf("\nNo driver is registered yet. Please ask the admin.\n");
        pressEnter(); return; } id = readRange("Driver ID: ", 1, 9999);
    printf("Password: "); scanf("%19s", pass); clearInputBuffer();
    pos = findDriver(list, n, id);
    if (pos != -1 && strcmp(list[pos].password, pass) == 0) {
        currentDriver = list[pos]; isDriverLoggedIn = 1;
        setActor("DRIVER %d", currentDriver.driverId);
        printf("\nLogin successful! Welcome, "); printName(currentDriver.name);
        printf("!\n"); } else { setActor("GUEST (tried driver %d)", id);
        printf("\nWrong Driver ID or password.\n"); setActor("GUEST");
        printf("Forgot your password? Use option 2 in the Driver Panel.\n"); }
    pressEnter(); } int requireDriverLogin(void) { if (!isDriverLoggedIn) {
        printf("\nPlease login first (option 1).\n"); pressEnter(); return 0; }
    return 1; } void viewDriverProfile(void) { Route routes[MAX_ROUTES];
    int rn = loadRoutes(routes, MAX_ROUTES); int bus, route; char label[100];
    getDriverAssignment(currentDriver.driverId, &bus, &route);
    printf("\n========== DRIVER PROFILE ==========\n\n");
    printf("Driver ID : %d\n", currentDriver.driverId); printf("Name      : ");
    printName(currentDriver.name); printf("\n");
    printf("Phone     : %s\n", currentDriver.phone); if (bus == 0)
        printf("Bus       : Not assigned\n"); else printf("Bus       : %d\n", bus);
    if (route == 0) printf("Route     : Not assigned\n"); else {
        routeLabel(routes, rn, route, label); printf("Route     : %s\n", label); }
    pressEnter(); } void viewAssignedBus(void) { Bus buses[MAX_BUSES];
    Booking bookings[MAX_BOOKINGS]; int bn = loadBuses(buses, MAX_BUSES);
    int kn = loadBookings(bookings, MAX_BOOKINGS); int bus, route, pos, booked;
    getDriverAssignment(currentDriver.driverId, &bus, &route);
    printf("\n--- Assigned Bus ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } pos = findBus(buses, bn, bus);
    booked = countBooked(bookings, kn, bus); printf("\nBus Number   : %d\n", bus);
    printf("Capacity     : %d seats\n", buses[pos].capacity);
    printf("Seats booked : %d\n", booked);
    printf("Seats free   : %d\n", buses[pos].capacity - booked); pressEnter(); }
void viewAssignedRoute(void) { Route routes[MAX_ROUTES];
    char start[MAX_PLACE], dest[MAX_PLACE], pickup[MAX_PLACE];
    int rn = loadRoutes(routes, MAX_ROUTES); int bus, route, pos;
    getDriverAssignment(currentDriver.driverId, &bus, &route);
    printf("\n--- Assigned Route ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } if (route == 0) {
        printf("\nYour bus (%d) has no schedule yet, so no route is set.\n", bus);
        pressEnter(); return; } pos = findRoute(routes, rn, route); if (pos == -1) {
        printf("\nYour route was removed by the admin. Please contact the admin.\n");
        pressEnter(); return; } spaced(routes[pos].startPoint, start);
    spaced(routes[pos].destination, dest);
    spaced(routes[pos].pickupLocation, pickup);
    printf("\nRoute ID        : %d\n", routes[pos].routeId);
    printf("Starting Point  : %s\n", start); printf("Destination     : %s\n", dest);
    printf("Pickup Location : %s\n", pickup);
    printf("Semester Fee    : %.2f BDT\n", routes[pos].semesterFee); pressEnter(); }
void viewDailySchedule(void) { Schedule sched[MAX_SCHEDULES];
    Route routes[MAX_ROUTES]; int sn = loadSchedules(sched, MAX_SCHEDULES);
    int rn = loadRoutes(routes, MAX_ROUTES); int bus, route, pos;
    char label[100], t1[20], t2[20], t3[20];
    getDriverAssignment(currentDriver.driverId, &bus, &route);
    printf("\n--- Daily Schedule ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } pos = findScheduleByBus(sched, sn, bus);
    if (pos == -1) {
        printf("\nYour bus (%d) has no schedule yet. Please contact the admin.\n", bus);
        pressEnter(); return; } routeLabel(routes, rn, sched[pos].routeId, label);
    formatTime(sched[pos].pickupTime, t1); formatTime(sched[pos].departureTime, t2);
    formatTime(sched[pos].returnTime, t3); printf("\nBus            : %d\n", bus);
    printf("Route          : %s\n", label); printf("Pickup Time    : %s\n", t1);
    printf("Departure Time : %s\n", t2); printf("Return Time    : %s\n", t3);
    pressEnter(); } void viewPassengerList(void) { Booking bookings[MAX_BOOKINGS];
    Booking pass[MAX_BOOKINGS]; Student students[MAX_STUDENTS]; Bus buses[MAX_BUSES];
    Booking tmp; int kn = loadBookings(bookings, MAX_BOOKINGS);
    int sn = loadStudents(students, MAX_STUDENTS);
    int bn = loadBuses(buses, MAX_BUSES);
    int bus, route, i, j, count = 0, found, bpos;
    char name[MAX_NAME], dept[MAX_DEPT];
    getDriverAssignment(currentDriver.driverId, &bus, &route);
    printf("\n--- Passenger List ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } for (i = 0; i < kn; i++)
        if (bookings[i].status == 1 && bookings[i].busNumber == bus)
            pass[count++] = bookings[i]; if (count == 0) {
        printf("\nNo passenger has booked a seat on Bus %d yet.\n", bus);
        pressEnter(); return; } for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (pass[j].seatNumber > pass[j + 1].seatNumber) { tmp = pass[j];
                pass[j] = pass[j + 1]; pass[j + 1] = tmp; }
    printf("\nBus %d\n\n", bus);
    printf("%-5s %-12s %-20s %-14s %-13s\n", "Seat", "Student ID", "Name", "Department", "Phone");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) { found = -1; for (j = 0; j < sn; j++)
            if (strcmp(students[j].studentId, pass[i].studentId) == 0) found = j;
        if (found == -1) printf("%-5d %-12s %-20s %-14s %-13s\n", pass[i].seatNumber,
                   pass[i].studentId, "(unknown)", "-", "-"); else {
            spaced(students[found].name, name);
            spaced(students[found].department, dept);
            printf("%-5d %-12s %-20.20s %-14.14s %-13s\n", pass[i].seatNumber,
                   pass[i].studentId, name, dept, students[found].phone); } }
    bpos = findBus(buses, bn, bus); printf("\nTotal passengers: %d", count);
    if (bpos != -1) printf(" of %d seats", buses[bpos].capacity); printf("\n");
    pressEnter(); } void forgotDriverPassword(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); int id, pos, attempts, verified = 0;
    char phone[MAX_PHONE], newPass[MAX_PASS], confirmPass[MAX_PASS];
    printf("\n--- Driver: Forgot Password ---\n"); if (isDriverLoggedIn) {
        printf("\nYou are logged in. Go back to the Main Menu to log out first.\n");
        pressEnter(); return; } if (n == 0) {
        printf("\nNo driver is registered yet. Please ask the admin.\n");
        pressEnter(); return; } id = readRange("Driver ID: ", 1, 9999);
    pos = findDriver(list, n, id); if (pos == -1) {
        printf("\nNo driver found with this ID.\n"); pressEnter(); return; }
    printf("\nTo verify it is you, enter the phone number the admin registered for you.\n");
    for (attempts = 1; attempts <= 3 && !verified; attempts++) {
        printf("Registered Phone (attempt %d of 3): ", attempts);
        scanf("%14s", phone); clearInputBuffer();
        if (strcmp(list[pos].phone, phone) == 0) verified = 1; else
            printf("Phone number does not match.\n"); } if (!verified) {
        printf("\nToo many wrong attempts. Please contact the admin.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(list[pos].password, newPass);
    setActor("GUEST (driver %d)", id); if (saveDrivers(list, n))
        printf("\nPassword changed successfully! You can now login with the new password.\n");
    else printf("\nError: could not save the new password.\n"); setActor("GUEST");
    pressEnter(); } int saveCurrentDriver(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS);
    int pos = findDriver(list, n, currentDriver.driverId); if (pos == -1) return 0;
    strcpy(list[pos].name, currentDriver.name);
    strcpy(list[pos].phone, currentDriver.phone);
    strcpy(list[pos].password, currentDriver.password); return saveDrivers(list, n);
} void updateDriverField(int field) { Driver old = currentDriver;
    printf("\n--- Update Profile ---\n");
    printf("(Driver ID, bus and route are set by the admin.)\n\n"); if (field == 1)
        readWord("New Name: ", currentDriver.name, MAX_NAME); else
        readPhone("New Phone (11 digits): ", currentDriver.phone);
    if (saveCurrentDriver()) printf("\nProfile updated successfully!\n"); else {
        currentDriver = old; printf("\nError: could not save changes.\n"); }
    pressEnter(); } void changeDriverPassword(void) {
    char current[MAX_PASS], newPass[MAX_PASS], confirmPass[MAX_PASS], oldPass[MAX_PASS];
    printf("\n--- Change Password ---\n"); printf("Current Password: ");
    scanf("%19s", current); clearInputBuffer();
    if (strcmp(current, currentDriver.password) != 0) {
        printf("\nWrong current password. Password was not changed.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(oldPass, currentDriver.password);
    strcpy(currentDriver.password, newPass); if (saveCurrentDriver())
        printf("\nPassword changed successfully!\n"); else {
        strcpy(currentDriver.password, oldPass);
        printf("\nError: could not save the new password.\n"); } pressEnter(); }
void driverProfileMenu(void) { int choice; do { clearScreen();
        printf("\n========== MY PROFILE ==========\n\n");
        printf("1. View Profile\n"); printf("2. Update Name\n");
        printf("3. Update Phone Number\n"); printf("4. Change Password\n");
        printf("5. Back\n"); printf("\nEnter Your Choice: "); choice = readInt();
        switch (choice) { case 1: viewDriverProfile();       break;
        case 2: updateDriverField(1);      break;
        case 3: updateDriverField(2);      break;
        case 4: changeDriverPassword();    break; case 5: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 5); } void driverPanel(void) { int choice; do { clearScreen();
        printf("\n========== DRIVER PANEL ==========\n"); if (isDriverLoggedIn) {
            printf("Logged in as: "); printName(currentDriver.name);
            printf(" (ID %d)\n", currentDriver.driverId); } printf("\n");
        printf("1. Driver Login\n"); printf("2. Forgot Password\n");
        printf("3. My Profile (View / Update)\n"); printf("4. View Assigned Bus\n");
        printf("5. View Assigned Route\n"); printf("6. View Daily Schedule\n");
        printf("7. View Passenger List\n"); printf("8. Back to Main Menu\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: loginDriver();         break; case 2: forgotDriverPassword(); break;
        case 3: if (requireDriverLogin()) driverProfileMenu();  break;
        case 4: if (requireDriverLogin()) viewAssignedBus();    break;
        case 5: if (requireDriverLogin()) viewAssignedRoute();  break;
        case 6: if (requireDriverLogin()) viewDailySchedule();  break;
        case 7: if (requireDriverLogin()) viewPassengerList();  break;
        case 8: if (isDriverLoggedIn) { logActivity("Logged out"); setActor("GUEST"); }
                isDriverLoggedIn = 0; break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 8); } void printDashboard(void) {
    Student students[MAX_STUDENTS]; Driver drivers[MAX_DRIVERS];
    Bus buses[MAX_BUSES]; Route routes[MAX_ROUTES]; Booking bookings[MAX_BOOKINGS];
    Payment payments[MAX_PAYMENTS]; Complaint comps[MAX_COMPLAINTS];
    int sn = loadStudents(students, MAX_STUDENTS);
    int dn = loadDrivers(drivers, MAX_DRIVERS); int bn = loadBuses(buses, MAX_BUSES);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int pn = loadPayments(payments, MAX_PAYMENTS);
    int cn = loadComplaints(comps, MAX_COMPLAINTS); Volunteer vols[MAX_VOLUNTEERS];
    Issue issues[MAX_ISSUES]; int vn = loadVolunteers(vols, MAX_VOLUNTEERS);
    int isn = loadIssues(issues, MAX_ISSUES);
    int i, active = 0, paidCount = 0, pending = 0, pendingComplaints = 0, openIssues = 0;
    float collected = 0; for (i = 0; i < kn; i++) if (bookings[i].status == 1) {
            active++;
            if (findPayment(payments, pn, bookings[i].studentId, bookings[i].routeId) == -1)
                pending++; } for (i = 0; i < pn; i++)
        if (payments[i].status == 1 && strcmp(payments[i].semester, currentSemester) == 0)
        { paidCount++; collected += payments[i].amount; } for (i = 0; i < cn; i++)
        if (comps[i].status == 0) pendingComplaints++; for (i = 0; i < isn; i++)
        if (issues[i].status == 0) openIssues++;
    printf("\n+--------------------------------------------+\n");
    printf("|                 DASHBOARD                  |\n");
    printf("+--------------------------------------------+\n");
    printf("  Current Semester  : %s\n", semesterShown(currentSemester));
    printf("  Total Students    : %-6d Total Drivers : %d\n", sn, dn);
    printf("  Total Buses       : %-6d Total Routes  : %d\n", bn, rn);
    printf("  Volunteers        : %-6d Open Problems : %d\n", vn, openIssues);
    printf("  Active Bookings   : %-6d (all records: %d)\n", active, kn);
    printf("  Payments Received : %-6d (%.2f BDT)\n", paidCount, collected);
    printf("  Pending Payments  : %d\n", pending);
    printf("  Pending Complaints: %d\n", pendingComplaints);
    printf("+--------------------------------------------+\n"); }
void printStudentTable(Student list[], int n) { int i;
    char name[MAX_NAME], dept[MAX_DEPT];
    printf("\n%-12s %-18s %-16s %-9s %-13s\n", "Student ID", "Name", "Department", "Gender", "Phone");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { spaced(list[i].name, name);
        spaced(list[i].department, dept);
        printf("%-12s %-18.18s %-16.16s %-9.9s %-13s\n", list[i].studentId, name, dept,
               genderShown(list[i].gender), list[i].phone); } }
void viewAllStudents(void) { Student list[MAX_STUDENTS];
    int n = loadStudents(list, MAX_STUDENTS); printf("\n--- All Students ---\n");
    if (n == 0) printf("\nNo student has registered yet.\n"); else {
        printStudentTable(list, n); printf("\nTotal students: %d\n", n); }
    pressEnter(); } void searchStudent(void) { Student list[MAX_STUDENTS];
    int n = loadStudents(list, MAX_STUDENTS); int i, found = -1; char id[MAX_ID];
    printf("\n--- Search Student ---\n"); printf("Student ID: "); scanf("%14s", id);
    clearInputBuffer(); for (i = 0; i < n; i++)
        if (strcmp(list[i].studentId, id) == 0) found = i; if (found == -1)
        printf("\nNo student found with ID %s.\n", id); else
        printStudentTable(&list[found], 1); pressEnter(); }
void adminResetPassword(void) { Student list[MAX_STUDENTS];
    int n = loadStudents(list, MAX_STUDENTS); int i, pos = -1; char id[MAX_ID];
    printf("\n--- Reset Student Password ---\n"); printf("Student ID: ");
    scanf("%14s", id); clearInputBuffer(); for (i = 0; i < n; i++)
        if (strcmp(list[i].studentId, id) == 0) pos = i; if (pos == -1) {
        printf("\nNo student found with ID %s.\n", id); pressEnter(); return; }
    readPassword("Temporary Password (min 4 characters): ", list[pos].password);
    if (saveStudents(list, n)) { printf("\nPassword reset for student %s.\n", id);
        printf("Tell the student to change it in Student Panel -> My Profile.\n"); }
    else printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteStudent(void) { Student list[MAX_STUDENTS];
    Booking bookings[MAX_BOOKINGS]; int n = loadStudents(list, MAX_STUDENTS);
    int kn = loadBookings(bookings, MAX_BOOKINGS); int i, pos = -1;
    char id[MAX_ID], confirm; printf("\n--- Delete Student ---\n"); if (n == 0) {
        printf("\nNo student has registered yet.\n"); pressEnter(); return; }
    printStudentTable(list, n); printf("\nStudent ID to delete: ");
    scanf("%14s", id); clearInputBuffer(); for (i = 0; i < n; i++)
        if (strcmp(list[i].studentId, id) == 0) pos = i; if (pos == -1) {
        printf("\nNo student found with ID %s.\n", id); pressEnter(); return; }
    if (findActiveBooking(bookings, kn, id) != -1) {
        printf("\nThis student still has an active booking!\n");
        printf("Cancel it first (Manage Bookings -> Cancel a Booking), then delete.\n");
        pressEnter(); return; }
    printf("Are you sure you want to delete student %s? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveStudents(list, n)) { printf("\nStudent %s deleted successfully!\n", id);
        printf("(Old payment and complaint records are kept for history.)\n"); } else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void manageStudents(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE STUDENTS ==========\n\n");
        printf("1. View All Students\n"); printf("2. Search by Student ID\n");
        printf("3. Reset Student Password\n"); printf("4. Delete Student\n");
        printf("5. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) { case 1: viewAllStudents();    break;
        case 2: searchStudent();      break; case 3: adminResetPassword(); break;
        case 4: deleteStudent();      break; case 5: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 5); } void printBookingTable(Booking list[], int n) {
    Route routes[MAX_ROUTES]; int rn = loadRoutes(routes, MAX_ROUTES); int i;
    char label[100];
    printf("\n%-6s %-12s %-5s %-5s %-24s %-10s\n", "ID", "Student ID", "Bus", "Seat", "Route", "Status");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { routeLabel(routes, rn, list[i].routeId, label);
        printf("%-6d %-12s %-5d %-5d %-24.24s %-10s\n", list[i].bookingId, list[i].studentId,
               list[i].busNumber, list[i].seatNumber, label,
               list[i].status == 1 ? "Booked" : "Cancelled"); } }
void viewAllBookings(void) { Booking list[MAX_BOOKINGS];
    int n = loadBookings(list, MAX_BOOKINGS); int i, active = 0;
    printf("\n--- All Bookings ---\n"); if (n == 0)
        printf("\nNo booking has been made yet.\n"); else {
        printBookingTable(list, n); for (i = 0; i < n; i++) if (list[i].status == 1)
                active++;
        printf("\nTotal: %d    Booked: %d    Cancelled: %d\n", n, active, n - active);
    } pressEnter(); } void viewBookingsByBus(void) { Booking all[MAX_BOOKINGS];
    Booking found[MAX_BOOKINGS]; int n = loadBookings(all, MAX_BOOKINGS);
    int i, count = 0, bus; printf("\n--- Bookings of a Bus ---\n");
    bus = readRange("Bus Number: ", 1, 9999); for (i = 0; i < n; i++)
        if (all[i].busNumber == bus) found[count++] = all[i]; if (count == 0)
        printf("\nNo booking found for Bus %d.\n", bus); else {
        printBookingTable(found, count);
        printf("\nActive bookings on Bus %d: %d\n", bus, countBooked(all, n, bus)); }
    pressEnter(); } void adminCancelBooking(void) { Booking list[MAX_BOOKINGS];
    int n = loadBookings(list, MAX_BOOKINGS); int i, id, pos = -1; char confirm;
    printf("\n--- Cancel a Booking ---\n"); if (n == 0) {
        printf("\nNo booking has been made yet.\n"); pressEnter(); return; }
    printBookingTable(list, n);
    id = readRange("\nEnter Booking ID to cancel: ", 1, 99999);
    for (i = 0; i < n; i++) if (list[i].bookingId == id) pos = i; if (pos == -1) {
        printf("\nBooking not found!\n"); pressEnter(); return; }
    if (list[pos].status == 0) { printf("\nThis booking is already cancelled.\n");
        pressEnter(); return; }
    printf("Cancel booking %d (student %s, Bus %d, Seat %d)? (y/n): ", id, list[pos].studentId,
           list[pos].busNumber, list[pos].seatNumber); scanf(" %c", &confirm);
    clearInputBuffer(); if (confirm != 'y' && confirm != 'Y') {
        printf("\nCancellation aborted.\n"); pressEnter(); return; }
    list[pos].status = 0; if (saveBookings(list, n))
        printf("\nBooking %d cancelled. The seat is free again.\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void manageBookings(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE BOOKINGS ==========\n\n");
        printf("1. View All Bookings\n"); printf("2. View Bookings of a Bus\n");
        printf("3. Cancel a Booking\n"); printf("4. Back to Admin Panel\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: viewAllBookings();     break; case 2: viewBookingsByBus();   break;
        case 3: adminCancelBooking();  break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); } void printBar(int percent) { char bar[11];
    int i, filled = (percent + 5) / 10; if (filled > 10) filled = 10;
    for (i = 0; i < 10; i++) bar[i] = (i < filled) ? '#' : '-'; bar[10] = '\0';
    printf("[%s] %3d%%", bar, percent); }
int isPendingBooking(Booking *b, Payment pays[], int pn) {
    return b->status == 1 && findPayment(pays, pn, b->studentId, b->routeId) == -1; }
void studentReport(void) { Student list[MAX_STUDENTS];
    Booking bookings[MAX_BOOKINGS]; char depts[30][MAX_DEPT], shown[MAX_DEPT];
    int deptCount[30]; int n = loadStudents(list, MAX_STUDENTS);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int i, j, dn = 0, found, withBooking = 0;
    printf("\n========== STUDENT REPORT ==========\n\n"); if (n == 0) {
        printf("No student has registered yet.\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) { found = -1; for (j = 0; j < dn; j++)
            if (strcmp(depts[j], list[i].department) == 0) found = j;
        if (found == -1 && dn < 30) { strcpy(depts[dn], list[i].department);
            deptCount[dn] = 0; found = dn++; } if (found != -1) deptCount[found]++;
        if (findActiveBooking(bookings, kn, list[i].studentId) != -1) withBooking++;
    } printf("Total students            : %d\n", n);
    printf("Students with a booking   : %d\n", withBooking);
    printf("Students without a booking: %d\n", n - withBooking); {
        int g, male = 0, female = 0, other = 0; for (g = 0; g < n; g++) {
            if (strcmp(list[g].gender, "Male") == 0) male++;
            else if (strcmp(list[g].gender, "Female") == 0) female++; else other++; }
        printf("\nGender: Male %d, Female %d, Other / Not set %d\n", male, female, other);
    } printf("\n%-22s %-9s %-20s\n", "Department", "Students", "Share");
    printf("----------------------------------------------------\n");
    for (i = 0; i < dn; i++) { spaced(depts[i], shown);
        printf("%-22.22s %-9d ", shown, deptCount[i]);
        printBar(deptCount[i] * 100 / n); printf("\n"); } pressEnter(); }
void busOccupancyReport(void) { Bus buses[MAX_BUSES]; Booking bookings[MAX_BOOKINGS];
    Schedule sched[MAX_SCHEDULES]; Route routes[MAX_ROUTES];
    int bn = loadBuses(buses, MAX_BUSES);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int sn = loadSchedules(sched, MAX_SCHEDULES);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int i, sp, booked, percent, totalSeats = 0, totalBooked = 0; char label[100];
    printf("\n========== BUS & SEAT OCCUPANCY REPORT ==========\n\n"); if (bn == 0) {
        printf("No bus has been added yet.\n"); pressEnter(); return; }
    printf("%-5s %-22s %-9s %-7s %-6s %-18s\n", "Bus", "Route", "Capacity", "Booked", "Free", "Occupancy");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < bn; i++) { sp = findScheduleByBus(sched, sn, buses[i].busNumber);
        if (sp == -1) strcpy(label, "(no schedule)"); else
            routeLabel(routes, rn, sched[sp].routeId, label);
        booked = countBooked(bookings, kn, buses[i].busNumber);
        percent = buses[i].capacity > 0 ? booked * 100 / buses[i].capacity : 0;
        totalSeats += buses[i].capacity; totalBooked += booked;
        printf("%-5d %-22.22s %-9d %-7d %-6d ", buses[i].busNumber, label,
               buses[i].capacity, booked, buses[i].capacity - booked);
        printBar(percent); printf("\n"); }
    printf("\nTotal seats: %d    Booked: %d    Free: %d\n", totalSeats, totalBooked, totalSeats - totalBooked);
    pressEnter(); } void bookingReport(void) { Booking bookings[MAX_BOOKINGS];
    Route routes[MAX_ROUTES]; int kn = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int i, j, active = 0, cancelled = 0, a, c; char label[100];
    printf("\n========== BOOKING REPORT ==========\n\n"); if (kn == 0) {
        printf("No booking has been made yet.\n"); pressEnter(); return; }
    for (i = 0; i < kn; i++) { if (bookings[i].status == 1) active++; else
            cancelled++; } printf("Total booking records: %d\n", kn);
    printf("Active bookings      : %d\n", active);
    printf("Cancelled bookings   : %d\n", cancelled);
    printf("\n%-24s %-8s %-10s\n", "Route", "Active", "Cancelled");
    printf("------------------------------------------\n"); for (i = 0; i < rn; i++)
    { a = 0; c = 0; for (j = 0; j < kn; j++)
            if (bookings[j].routeId == routes[i].routeId) {
                if (bookings[j].status == 1) a++; else c++; }
        routeLabel(routes, rn, routes[i].routeId, label);
        printf("%-24.24s %-8d %-10d\n", label, a, c); } pressEnter(); }
void paymentReport(void) { Payment pays[MAX_PAYMENTS];
    Booking bookings[MAX_BOOKINGS]; Route routes[MAX_ROUTES]; char sems[20][MAX_SEM];
    int semPaid[20]; float semTotal[20]; int pn = loadPayments(pays, MAX_PAYMENTS);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int i, j, rp, sn = 0, found, paidCount = 0, pendingCount = 0, paid, pending, percent;
    float collected = 0, due = 0, routeCollected; char label[100];
    printf("\n========== PAYMENT REPORT ==========\n");
    printf("Current semester: %s\n\n", semesterShown(currentSemester));
    for (i = 0; i < pn; i++)
        if (pays[i].status == 1 && strcmp(pays[i].semester, currentSemester) == 0) {
            paidCount++; collected += pays[i].amount; } for (i = 0; i < kn; i++)
        if (isPendingBooking(&bookings[i], pays, pn)) { pendingCount++;
            rp = findRoute(routes, rn, bookings[i].routeId); if (rp != -1)
                due += routes[rp].semesterFee; }
    percent = (collected + due) > 0 ? (int)(collected * 100 / (collected + due)) : 0;
    printf("Payments received : %d\n", paidCount);
    printf("Total collected   : %.2f BDT\n", collected);
    printf("Pending payments  : %d\n", pendingCount);
    printf("Total still due   : %.2f BDT\n", due); printf("Collection rate   : ");
    printBar(percent); printf("\n");
    printf("\n%-24s %-6s %-14s %-8s\n", "Route (this semester)", "Paid", "Collected", "Pending");
    printf("----------------------------------------------------\n");
    for (i = 0; i < rn; i++) { paid = 0; pending = 0; routeCollected = 0;
        for (j = 0; j < pn; j++)
            if (pays[j].status == 1 && pays[j].routeId == routes[i].routeId &&
                strcmp(pays[j].semester, currentSemester) == 0) { paid++;
                routeCollected += pays[j].amount; } for (j = 0; j < kn; j++)
            if (bookings[j].routeId == routes[i].routeId && isPendingBooking(&bookings[j], pays, pn))
                pending++; routeLabel(routes, rn, routes[i].routeId, label);
        printf("%-24.24s %-6d %-14.2f %-8d\n", label, paid, routeCollected, pending);
    } for (i = 0; i < pn; i++) { if (pays[i].status != 1) continue; found = -1;
        for (j = 0; j < sn; j++) if (strcmp(sems[j], pays[i].semester) == 0)
                found = j; if (found == -1 && sn < 20) {
            strcpy(sems[sn], pays[i].semester); semPaid[sn] = 0; semTotal[sn] = 0;
            found = sn++; } if (found != -1) { semPaid[found]++;
            semTotal[found] += pays[i].amount; } }
    printf("\n%-16s %-10s %-14s\n", "Semester", "Payments", "Collected");
    printf("----------------------------------------\n"); if (sn == 0)
        printf("No payment has been received yet.\n"); for (i = 0; i < sn; i++)
        printf("%-16s %-10d %-14.2f\n", semesterShown(sems[i]), semPaid[i], semTotal[i]);
    pressEnter(); } void pendingPaymentsList(void) { Payment pays[MAX_PAYMENTS];
    Booking bookings[MAX_BOOKINGS]; Route routes[MAX_ROUTES];
    Student students[MAX_STUDENTS]; int pn = loadPayments(pays, MAX_PAYMENTS);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int rn = loadRoutes(routes, MAX_ROUTES);
    int sn = loadStudents(students, MAX_STUDENTS); int i, j, count = 0, sp, rp;
    float total = 0; char label[100], name[MAX_NAME];
    printf("\n========== PENDING PAYMENTS (%s) ==========\n\n", semesterShown(currentSemester));
    printf("%-12s %-20s %-22s %-12s\n", "Student ID", "Name", "Route", "Amount Due");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < kn; i++) { if (!isPendingBooking(&bookings[i], pays, pn))
            continue; strcpy(name, "(unknown)"); for (j = 0; j < sn; j++)
            if (strcmp(students[j].studentId, bookings[i].studentId) == 0)
                spaced(students[j].name, name);
        routeLabel(routes, rn, bookings[i].routeId, label);
        rp = findRoute(routes, rn, bookings[i].routeId); sp = (rp != -1);
        printf("%-12s %-20.20s %-22.22s %-12.2f\n", bookings[i].studentId, name, label,
               sp ? routes[rp].semesterFee : 0.0f); if (sp)
            total += routes[rp].semesterFee; count++; } if (count == 0)
        printf("\nGood news: no pending payment.\n"); else
        printf("\nStudents with pending payment: %d    Total due: %.2f BDT\n", count, total);
    pressEnter(); } void complaintReport(void) { Complaint list[MAX_COMPLAINTS];
    int n = loadComplaints(list, MAX_COMPLAINTS);
    const char *types[5] = {"Bus_Delay", "Driver_Behaviour", "Seat_Problem",
                            "Transportation_Problem", "Other_Issue"};
    int i, j, pending = 0, p, r; char shown[MAX_NAME];
    printf("\n========== COMPLAINT REPORT ==========\n\n"); if (n == 0) {
        printf("No complaint has been submitted yet.\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) if (list[i].status == 0) pending++;
    printf("Total complaints: %d\n", n); printf("Pending         : %d\n", pending);
    printf("Resolved        : %d\n", n - pending);
    printf("\n%-24s %-9s %-9s\n", "Type", "Pending", "Resolved");
    printf("------------------------------------------\n"); for (i = 0; i < 5; i++) {
        p = 0; r = 0; for (j = 0; j < n; j++)
            if (strcmp(list[j].type, types[i]) == 0) { if (list[j].status == 0) p++;
                else r++; } spaced(types[i], shown);
        printf("%-24s %-9d %-9d\n", shown, p, r); } pressEnter(); }
#define LOG_LINE 300
int showLogEntries(int keep, const char *filter) { FILE *fp = fopen(LOG_FILE, "r");
    char ring[50][LOG_LINE]; char line[LOG_LINE]; int total = 0, i, n, start;
    if (keep > 50) keep = 50; if (fp == NULL) return 0;
    while (fgets(line, sizeof(line), fp) != NULL) { line[strcspn(line, "\n")] = '\0';
        if (filter != NULL && filter[0] != '\0' && strstr(line, filter) == NULL)
            continue; strcpy(ring[total % keep], line); total++; } fclose(fp);
    n = (total < keep) ? total : keep; start = (total > keep) ? total % keep : 0;
    for (i = 0; i < n; i++) printf("%s\n", ring[(start + i) % keep]); return total; }
void viewActivityLog(void) { int choice, shown; char text[50], confirm; FILE *fp; do
    { clearScreen(); printf("\n========== ACTIVITY LOG ==========\n\n");
        printf("1. View Latest 20 Entries\n");
        printf("2. Search Entries (Student ID, Driver, word...)\n");
        printf("3. Clear Log\n"); printf("4. Back\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: clearScreen(); printf("\n--- Latest Activity ---\n\n");
            shown = showLogEntries(20, ""); if (shown == 0)
                printf("No activity has been recorded yet.\n"); pressEnter(); break;
        case 2: readLine("Search for: ", text, sizeof(text)); clearScreen();
            printf("\n--- Entries containing \"%s\" (latest 50) ---\n\n", text);
            shown = showLogEntries(50, text); if (shown == 0)
                printf("No matching entry found.\n"); else
                printf("\nMatching entries: %d\n", shown); pressEnter(); break;
        case 3: printf("Delete the whole activity log? (y/n): ");
            scanf(" %c", &confirm); clearInputBuffer();
            if (confirm == 'y' || confirm == 'Y') { fp = fopen(LOG_FILE, "w");
                if (fp != NULL) fclose(fp);
                printf("\nActivity log cleared successfully.\n"); } else
                printf("\nCancelled. The log was not changed.\n"); pressEnter();
            break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); } void viewReports(void) { int choice; do { clearScreen();
        printf("\n========== REPORTS ==========\n\n"); printf("1. Student Report\n");
        printf("2. Bus & Seat Occupancy Report\n"); printf("3. Booking Report\n");
        printf("4. Payment Report\n"); printf("5. Pending Payments List\n");
        printf("6. Complaint Report\n"); printf("7. Activity Log\n");
        printf("8. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) {
        case 1: clearScreen(); studentReport();         break;
        case 2: clearScreen(); busOccupancyReport();    break;
        case 3: clearScreen(); bookingReport();         break;
        case 4: clearScreen(); paymentReport();         break;
        case 5: clearScreen(); pendingPaymentsList();   break;
        case 6: clearScreen(); complaintReport();       break;
        case 7: viewActivityLog();                      break; case 8: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 8); } int loadVolunteers(Volunteer list[], int max) {
    FILE *fp = fopen(VOLUNTEER_FILE, "r"); int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %49s %14s %19s %d", &list[n].volunteerId, list[n].name,
                             list[n].phone, list[n].password, &list[n].busNumber) == 5)
        n++; fclose(fp); return n; } int saveVolunteers(Volunteer list[], int n) {
    int i; FILE *fp = fopen(VOLUNTEER_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %s %s %d\n", list[i].volunteerId, list[i].name,
                list[i].phone, list[i].password, list[i].busNumber); fclose(fp);
    return 1; } int findVolunteer(Volunteer list[], int n, int id) { int i;
    for (i = 0; i < n; i++) if (list[i].volunteerId == id) return i; return -1; }
int loadIssues(Issue list[], int max) { FILE *fp = fopen(ISSUE_FILE, "r");
    char line[400]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%d|%d|%19[^|]|%29[^|]|%d|%199[^\n]", &list[n].issueId, &list[n].busNumber,
                   &list[n].volunteerId, list[n].date, list[n].type, &list[n].status, list[n].text) == 7)
            n++; fclose(fp); return n; } int saveIssues(Issue list[], int n) { int i;
    FILE *fp = fopen(ISSUE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%d|%d|%s|%s|%d|%s\n", list[i].issueId, list[i].busNumber,
                list[i].volunteerId, list[i].date, list[i].type, list[i].status, list[i].text);
    fclose(fp); return 1; } void printIssues(Issue list[], int n) { int i;
    char type[30]; for (i = 0; i < n; i++) { spaced(list[i].type, type);
        printf("\n[Report %d] Bus %d | Volunteer %d | %s | %s | %s\n", list[i].issueId,
               list[i].busNumber, list[i].volunteerId, list[i].date, type,
               list[i].status == 1 ? "Resolved" : "Open");
        printf("   \"%s\"\n", list[i].text); } } void todayString(char *out) {
    time_t now = time(NULL); strftime(out, 12, "%Y-%m-%d", localtime(&now)); }
int boardedToday(int bus, const char *studentId, char *timeOut) {
    FILE *fp = fopen(ATTENDANCE_FILE, "r");
    char line[100], today[12], d[12], t[8], sid[MAX_ID]; int b, found = 0;
    if (fp == NULL) return 0; todayString(today);
    while (fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%11s %7s %d %14s", d, t, &b, sid) == 4 &&
            b == bus && strcmp(d, today) == 0 && strcmp(sid, studentId) == 0) {
            found = 1; if (timeOut != NULL) strcpy(timeOut, t); break; } fclose(fp);
    return found; } int markBoarded(int bus, const char *studentId) { FILE *fp;
    char today[12], tm[8]; time_t now; if (boardedToday(bus, studentId, NULL))
        return 0; fp = fopen(ATTENDANCE_FILE, "a"); if (fp == NULL) return 0;
    now = time(NULL); todayString(today);
    strftime(tm, sizeof(tm), "%H:%M", localtime(&now));
    fprintf(fp, "%s %s %d %s\n", today, tm, bus, studentId); fclose(fp); return 1; }
int collectPassengers(int bus, Booking out[], int max) { Booking all[MAX_BOOKINGS];
    Booking tmp; int n = loadBookings(all, MAX_BOOKINGS); int i, j, count = 0;
    for (i = 0; i < n; i++)
        if (all[i].status == 1 && all[i].busNumber == bus && count < max)
            out[count++] = all[i]; for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (out[j].seatNumber > out[j + 1].seatNumber) { tmp = out[j];
                out[j] = out[j + 1]; out[j + 1] = tmp; } return count; }
void showExtraBoarders(int bus, Booking pass[], int count) {
    FILE *fp = fopen(ATTENDANCE_FILE, "r"); Student students[MAX_STUDENTS];
    int sn = loadStudents(students, MAX_STUDENTS);
    char line[100], today[12], d[12], t[8], sid[MAX_ID], name[MAX_NAME];
    int b, i, j, listed, extra = 0; if (fp == NULL) return; todayString(today);
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%11s %7s %d %14s", d, t, &b, sid) != 4 || b != bus || strcmp(d, today) != 0)
            continue; listed = 0; for (i = 0; i < count; i++)
            if (strcmp(pass[i].studentId, sid) == 0) listed = 1; if (listed)
            continue; strcpy(name, "(unknown)"); for (j = 0; j < sn; j++)
            if (strcmp(students[j].studentId, sid) == 0)
                spaced(students[j].name, name); if (extra == 0)
            printf("\nBoarded with a transport card but no booked seat on this bus:\n");
        printf("   %-12s %-20.20s at %s\n", sid, name, t); extra++; } fclose(fp); }
void showPassengers(int bus) { Booking pass[MAX_BOOKINGS];
    Student students[MAX_STUDENTS]; Bus buses[MAX_BUSES];
    int count = collectPassengers(bus, pass, MAX_BOOKINGS);
    int sn = loadStudents(students, MAX_STUDENTS);
    int bn = loadBuses(buses, MAX_BUSES); int i, j, found, boarded = 0, bpos;
    char name[MAX_NAME], tm[8], status[20], today[12]; todayString(today);
    printf("\nBus %d    Date: %s\n", bus, today); if (count == 0) {
        printf("\nNo passenger has booked a seat on this bus yet.\n");
        showExtraBoarders(bus, pass, count); return; }
    printf("\n%-5s %-12s %-20s %-13s %-14s\n", "Seat", "Student ID", "Name", "Phone", "Boarding");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) { found = -1; for (j = 0; j < sn; j++)
            if (strcmp(students[j].studentId, pass[i].studentId) == 0) found = j;
        if (found == -1) strcpy(name, "(unknown)"); else
            spaced(students[found].name, name);
        if (boardedToday(bus, pass[i].studentId, tm)) {
            sprintf(status, "Boarded %s", tm); boarded++; } else
            strcpy(status, "Not boarded");
        printf("%-5d %-12s %-20.20s %-13s %-14s\n", pass[i].seatNumber, pass[i].studentId, name,
               found == -1 ? "-" : students[found].phone, status); }
    bpos = findBus(buses, bn, bus);
    printf("\nBoarded: %d of %d passengers", boarded, count); if (bpos != -1)
        printf("  (bus capacity %d)", buses[bpos].capacity); printf("\n");
    showExtraBoarders(bus, pass, count); }
void printVolunteerTable(Volunteer list[], int n) { int i;
    char name[MAX_NAME], busStr[12];
    printf("\n%-4s %-22s %-13s %-6s\n", "ID", "Name", "Phone", "Bus");
    printf("------------------------------------------\n"); for (i = 0; i < n; i++) {
        spaced(list[i].name, name); if (list[i].busNumber == 0) strcpy(busStr, "-");
        else sprintf(busStr, "%d", list[i].busNumber);
        printf("%-4d %-22.22s %-13s %-6s\n", list[i].volunteerId, name, list[i].phone, busStr);
    } } int readVolunteerBus(const char *prompt) { Bus buses[MAX_BUSES];
    int bn = loadBuses(buses, MAX_BUSES); int bus = readRange(prompt, 0, 9999);
    if (bus != 0 && findBus(buses, bn, bus) == -1) {
        printf("\nNo bus with this number. Add the bus first (Manage Buses).\n");
        return -1; } return bus; } void addVolunteer(void) {
    Volunteer list[MAX_VOLUNTEERS]; Volunteer v; FILE *fp;
    int n = loadVolunteers(list, MAX_VOLUNTEERS); int i, maxId = 0;
    printf("\n--- Add Transport Volunteer ---\n"); if (n >= MAX_VOLUNTEERS) {
        printf("Volunteer list is full!\n"); pressEnter(); return; }
    for (i = 0; i < n; i++) if (list[i].volunteerId > maxId)
            maxId = list[i].volunteerId; v.volunteerId = maxId + 1;
    printf("Volunteer ID will be: %d\n", v.volunteerId);
    readWord("Volunteer Name: ", v.name, MAX_NAME);
    readPhone("Phone (11 digits): ", v.phone);
    readPassword("Password (min 4 characters): ", v.password);
    v.busNumber = readVolunteerBus("Assigned Bus Number (0 = not assigned): ");
    if (v.busNumber == -1) { pressEnter(); return; } fp = fopen(VOLUNTEER_FILE, "a");
    if (fp == NULL) { printf("\nError: could not open %s\n", VOLUNTEER_FILE);
        pressEnter(); return; }
    fprintf(fp, "%d %s %s %s %d\n", v.volunteerId, v.name, v.phone, v.password, v.busNumber);
    fclose(fp); printf("\nVolunteer %d added successfully!\n", v.volunteerId);
    pressEnter(); } void viewVolunteers(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    printf("\n--- All Volunteers ---\n"); if (n == 0)
        printf("\nNo volunteer found. Please add a volunteer first.\n"); else {
        printVolunteerTable(list, n); printf("\nTotal volunteers: %d\n", n); }
    pressEnter(); } void updateVolunteer(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS); int id, pos, bus;
    printf("\n--- Update Volunteer ---\n"); if (n == 0) {
        printf("\nNo volunteer found. Please add a volunteer first.\n");
        pressEnter(); return; } printVolunteerTable(list, n);
    id = readRange("\nEnter Volunteer ID to update: ", 1, 9999);
    pos = findVolunteer(list, n, id); if (pos == -1) {
        printf("\nVolunteer not found!\n"); pressEnter(); return; }
    readWord("New Name: ", list[pos].name, MAX_NAME);
    readPhone("New Phone (11 digits): ", list[pos].phone);
    bus = readVolunteerBus("New Assigned Bus Number (0 = not assigned): ");
    if (bus == -1) { pressEnter(); return; } list[pos].busNumber = bus;
    if (saveVolunteers(list, n))
        printf("\nVolunteer %d updated successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void deleteVolunteer(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS); int id, pos, i; char confirm;
    printf("\n--- Delete Volunteer ---\n"); if (n == 0) {
        printf("\nNo volunteer found. Please add a volunteer first.\n");
        pressEnter(); return; } printVolunteerTable(list, n);
    id = readRange("\nEnter Volunteer ID to delete: ", 1, 9999);
    pos = findVolunteer(list, n, id); if (pos == -1) {
        printf("\nVolunteer not found!\n"); pressEnter(); return; }
    printf("Are you sure you want to delete volunteer %d? (y/n): ", id);
    scanf(" %c", &confirm); clearInputBuffer(); if (confirm != 'y' && confirm != 'Y')
    { printf("\nDelete cancelled.\n"); pressEnter(); return; }
    for (i = pos; i < n - 1; i++) list[i] = list[i + 1]; n--;
    if (saveVolunteers(list, n))
        printf("\nVolunteer %d deleted successfully!\n", id); else
        printf("\nError: could not save changes.\n"); pressEnter(); }
void resetVolunteerPassword(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS); int id, pos;
    printf("\n--- Reset Volunteer Password ---\n"); if (n == 0) {
        printf("\nNo volunteer found. Please add a volunteer first.\n");
        pressEnter(); return; } printVolunteerTable(list, n);
    id = readRange("\nEnter Volunteer ID: ", 1, 9999);
    pos = findVolunteer(list, n, id); if (pos == -1) {
        printf("\nVolunteer not found!\n"); pressEnter(); return; }
    readPassword("Temporary Password (min 4 characters): ", list[pos].password);
    if (saveVolunteers(list, n)) {
        printf("\nPassword reset for volunteer %d.\n", id);
        printf("Tell the volunteer to change it in Volunteer Panel -> My Profile.\n");
    } else printf("\nError: could not save changes.\n"); pressEnter(); }
void viewProblemReports(void) { Issue list[MAX_ISSUES];
    int n = loadIssues(list, MAX_ISSUES); int i, open = 0;
    printf("\n--- Problem Reports from Volunteers ---\n"); if (n == 0)
        printf("\nNo problem has been reported yet.\n"); else { printIssues(list, n);
        for (i = 0; i < n; i++) if (list[i].status == 0) open++;
        printf("\nTotal: %d    Open: %d    Resolved: %d\n", n, open, n - open); }
    pressEnter(); } void resolveProblemReport(void) { Issue list[MAX_ISSUES];
    int n = loadIssues(list, MAX_ISSUES); int id, pos, i;
    printf("\n--- Resolve a Problem Report ---\n"); if (n == 0) {
        printf("\nNo problem has been reported yet.\n"); pressEnter(); return; }
    printIssues(list, n);
    id = readRange("\nEnter Report ID to mark as resolved: ", 1, 99999); pos = -1;
    for (i = 0; i < n; i++) if (list[i].issueId == id) pos = i; if (pos == -1)
        printf("\nReport not found!\n"); else if (list[pos].status == 1)
        printf("\nThis report is already resolved.\n"); else { list[pos].status = 1;
        if (saveIssues(list, n))
            printf("\nProblem report %d marked as resolved. Students no longer see this notice.\n", id);
        else printf("\nError: could not save changes.\n"); } pressEnter(); }
void adminAttendance(void) { Bus buses[MAX_BUSES];
    int bn = loadBuses(buses, MAX_BUSES); int bus;
    printf("\n--- Today's Attendance ---\n"); if (bn == 0) {
        printf("\nNo bus has been added yet.\n"); pressEnter(); return; }
    printBusTable(buses, bn); bus = readRange("\nBus Number: ", 1, 9999);
    if (findBus(buses, bn, bus) == -1) printf("\nBus not found!\n"); else
        showPassengers(bus); pressEnter(); } void manageVolunteers(void) {
    int choice; do { clearScreen();
        printf("\n========== MANAGE VOLUNTEERS ==========\n\n");
        printf("1. Add New Volunteer\n"); printf("2. View All Volunteers\n");
        printf("3. Update Volunteer (details / bus)\n");
        printf("4. Delete Volunteer\n"); printf("5. Reset Volunteer Password\n");
        printf("6. View Problem Reports\n"); printf("7. Mark Problem as Resolved\n");
        printf("8. Today's Attendance of a Bus\n");
        printf("9. Back to Admin Panel\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) {
        case 1: addVolunteer();           break;
        case 2: viewVolunteers();         break;
        case 3: updateVolunteer();        break;
        case 4: deleteVolunteer();        break;
        case 5: resetVolunteerPassword(); break;
        case 6: viewProblemReports();     break;
        case 7: resolveProblemReport();   break;
        case 8: adminAttendance();        break; case 9: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 9); } Volunteer currentVolunteer; int isVolunteerLoggedIn = 0;
int volunteerBusNow(void) { Volunteer list[MAX_VOLUNTEERS]; Bus buses[MAX_BUSES];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int bn = loadBuses(buses, MAX_BUSES);
    int pos = findVolunteer(list, n, currentVolunteer.volunteerId); if (pos == -1)
        return 0; currentVolunteer.busNumber = list[pos].busNumber;
    if (findBus(buses, bn, currentVolunteer.busNumber) == -1) return 0;
    return currentVolunteer.busNumber; } void loginVolunteer(void) {
    Volunteer list[MAX_VOLUNTEERS]; int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int id, pos; char pass[MAX_PASS]; if (isVolunteerLoggedIn) {
        printf("\nYou are already logged in as "); printName(currentVolunteer.name);
        printf(".\n"); pressEnter(); return; } printf("\n--- Volunteer Login ---\n");
    if (n == 0) {
        printf("\nNo volunteer is registered yet. Please ask the admin.\n");
        pressEnter(); return; } id = readRange("Volunteer ID: ", 1, 9999);
    printf("Password: "); scanf("%19s", pass); clearInputBuffer();
    pos = findVolunteer(list, n, id);
    if (pos != -1 && strcmp(list[pos].password, pass) == 0) {
        currentVolunteer = list[pos]; isVolunteerLoggedIn = 1;
        setActor("VOLUNTEER %d", currentVolunteer.volunteerId);
        printf("\nLogin successful! Welcome, "); printName(currentVolunteer.name);
        printf("!\n"); } else { setActor("GUEST (tried volunteer %d)", id);
        printf("\nWrong Volunteer ID or password.\n"); setActor("GUEST");
        printf("Forgot your password? Use option 2 in the Volunteer Panel.\n"); }
    pressEnter(); } int requireVolunteerLogin(void) { if (!isVolunteerLoggedIn) {
        printf("\nPlease login first (option 1).\n"); pressEnter(); return 0; }
    return 1; } void forgotVolunteerPassword(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int id, pos, attempts, verified = 0;
    char phone[MAX_PHONE], newPass[MAX_PASS], confirmPass[MAX_PASS];
    printf("\n--- Volunteer: Forgot Password ---\n"); if (isVolunteerLoggedIn) {
        printf("\nYou are logged in. Go back to the Main Menu to log out first.\n");
        pressEnter(); return; } if (n == 0) {
        printf("\nNo volunteer is registered yet. Please ask the admin.\n");
        pressEnter(); return; } id = readRange("Volunteer ID: ", 1, 9999);
    pos = findVolunteer(list, n, id); if (pos == -1) {
        printf("\nNo volunteer found with this ID.\n"); pressEnter(); return; }
    printf("\nTo verify it is you, enter the phone number the admin registered for you.\n");
    for (attempts = 1; attempts <= 3 && !verified; attempts++) {
        printf("Registered Phone (attempt %d of 3): ", attempts);
        scanf("%14s", phone); clearInputBuffer();
        if (strcmp(list[pos].phone, phone) == 0) verified = 1; else
            printf("Phone number does not match.\n"); } if (!verified) {
        printf("\nToo many wrong attempts. Please contact the admin.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(list[pos].password, newPass);
    setActor("GUEST (volunteer %d)", id); if (saveVolunteers(list, n))
        printf("\nPassword changed successfully! You can now login with the new password.\n");
    else printf("\nError: could not save the new password.\n"); setActor("GUEST");
    pressEnter(); } int saveCurrentVolunteer(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int pos = findVolunteer(list, n, currentVolunteer.volunteerId); if (pos == -1)
        return 0; strcpy(list[pos].phone, currentVolunteer.phone);
    strcpy(list[pos].password, currentVolunteer.password);
    return saveVolunteers(list, n); } void viewVolunteerProfile(void) {
    Schedule sched[MAX_SCHEDULES]; Route routes[MAX_ROUTES];
    int sn = loadSchedules(sched, MAX_SCHEDULES);
    int rn = loadRoutes(routes, MAX_ROUTES); int bus = volunteerBusNow(); int sp;
    char label[100]; printf("\n========== VOLUNTEER PROFILE ==========\n\n");
    printf("Volunteer ID : %d\n", currentVolunteer.volunteerId);
    printf("Name         : "); printName(currentVolunteer.name); printf("\n");
    printf("Phone        : %s\n", currentVolunteer.phone); if (bus == 0)
        printf("Bus          : Not assigned\n"); else {
        printf("Bus          : %d\n", bus); sp = findScheduleByBus(sched, sn, bus);
        if (sp != -1) { routeLabel(routes, rn, sched[sp].routeId, label);
            printf("Route        : %s\n", label); } } pressEnter(); }
void changeVolunteerPhone(void) { char old[MAX_PHONE];
    printf("\n--- Update Phone ---\n"); strcpy(old, currentVolunteer.phone);
    readPhone("New Phone (11 digits): ", currentVolunteer.phone);
    if (saveCurrentVolunteer()) printf("\nProfile updated successfully!\n"); else {
        strcpy(currentVolunteer.phone, old);
        printf("\nError: could not save changes.\n"); } pressEnter(); }
void changeVolunteerPassword(void) {
    char current[MAX_PASS], newPass[MAX_PASS], confirmPass[MAX_PASS], oldPass[MAX_PASS];
    printf("\n--- Change Password ---\n"); printf("Current Password: ");
    scanf("%19s", current); clearInputBuffer();
    if (strcmp(current, currentVolunteer.password) != 0) {
        printf("\nWrong current password. Password was not changed.\n");
        pressEnter(); return; }
    readPassword("New Password (min 4 characters): ", newPass);
    readPassword("Confirm New Password: ", confirmPass);
    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nThe two passwords do not match. Password was not changed.\n");
        pressEnter(); return; } strcpy(oldPass, currentVolunteer.password);
    strcpy(currentVolunteer.password, newPass); if (saveCurrentVolunteer())
        printf("\nPassword changed successfully!\n"); else {
        strcpy(currentVolunteer.password, oldPass);
        printf("\nError: could not save the new password.\n"); } pressEnter(); }
void volunteerProfileMenu(void) { int choice; do { clearScreen();
        printf("\n========== MY PROFILE ==========\n\n");
        printf("1. View Profile\n"); printf("2. Update Phone Number\n");
        printf("3. Change Password\n"); printf("4. Back\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: viewVolunteerProfile();      break;
        case 2: changeVolunteerPhone();      break;
        case 3: changeVolunteerPassword();   break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); } void volunteerPassengerList(void) {
    int bus = volunteerBusNow(); printf("\n--- Passenger List & Attendance ---\n");
    if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } showPassengers(bus); pressEnter(); }
void invalidCard(const char *id, const char *reason) {
    printf("\nResult: INVALID CARD (%s) - %s\n", id, reason); pressEnter(); }
void checkTransportCard(void) { Student students[MAX_STUDENTS];
    Booking bookings[MAX_BOOKINGS]; Payment pays[MAX_PAYMENTS];
    Route routes[MAX_ROUTES]; int sn = loadStudents(students, MAX_STUDENTS);
    int kn = loadBookings(bookings, MAX_BOOKINGS);
    int pn = loadPayments(pays, MAX_PAYMENTS);
    int rn = loadRoutes(routes, MAX_ROUTES); int bus = volunteerBusNow();
    int i, spos = -1, active, paid, cardId;
    char input[MAX_ID], studentId[MAX_ID], no[12], label[100], name[MAX_NAME], tm[8], reason[120];
    char confirm; printf("\n--- Check Transport Card ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } printf("Checking for Bus %d\n", bus);
    printf("Enter Student ID or Card No (example 231-15-001 or TC0001): ");
    scanf("%14s", input); clearInputBuffer(); strcpy(studentId, input);
    if ((input[0] == 'T' || input[0] == 't') && (input[1] == 'C' || input[1] == 'c'))
    { cardId = atoi(input + 2); studentId[0] = '\0'; for (i = 0; i < pn; i++)
            if (pays[i].paymentId == cardId && pays[i].status == 1)
                strcpy(studentId, pays[i].studentId); if (studentId[0] == '\0') {
            invalidCard(input, "no such card number."); return; } }
    for (i = 0; i < sn; i++) if (strcmp(students[i].studentId, studentId) == 0)
            spos = i; if (spos == -1) { invalidCard(studentId, "student not found.");
        return; } paid = findPayment(pays, pn, studentId, 0); if (paid == -1) {
        sprintf(reason, "semester fee not paid for %s.", semesterShown(currentSemester));
        invalidCard(studentId, reason); return; }
    active = findActiveBooking(bookings, kn, studentId);
    cardNumber(pays[paid].paymentId, no);
    routeLabel(routes, rn, pays[paid].routeId, label);
    spaced(students[spos].name, name);
    printf("\nResult: VALID CARD (%s)\n\n", studentId);
    printf("  Card No  : %s\n", no); printf("  Name     : %s\n", name);
    printf("  Route    : %s\n", label); if (active == -1)
        printf("  Seat     : no seat booked (card holder)\n");
    else if (bookings[active].busNumber == bus)
        printf("  Bus/Seat : %d / %d\n", bus, bookings[active].seatNumber); else
        printf("  Seat     : booked on Bus %d (you are on Bus %d)\n", bookings[active].busNumber, bus);
    printf("  Semester : %s\n", semesterShown(pays[paid].semester));
    if (boardedToday(bus, studentId, tm))
        printf("\n  Already boarded today at %s.\n", tm); else {
        printf("\nMark as boarded now? (y/n): "); scanf(" %c", &confirm);
        clearInputBuffer(); if (confirm == 'y' || confirm == 'Y') {
            markBoarded(bus, studentId);
            printf("%s marked as boarded.\n", studentId); } } pressEnter(); }
void markBoarding(void) { Booking pass[MAX_BOOKINGS]; int bus = volunteerBusNow();
    int count, i, seat, found; printf("\n--- Mark Boarding ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } do {
        count = collectPassengers(bus, pass, MAX_BOOKINGS); showPassengers(bus);
        if (count == 0) break;
        seat = readRange("\nSeat number that boarded (0 = finish): ", 0, 99);
        if (seat == 0) break; found = -1; for (i = 0; i < count; i++)
            if (pass[i].seatNumber == seat) found = i; if (found == -1)
            printf("\nNo passenger is booked on seat %d.\n", seat);
        else if (markBoarded(bus, pass[found].studentId))
            printf("\nSeat %d (%s) marked as boarded.\n", seat, pass[found].studentId);
        else printf("\nSeat %d was already marked as boarded today.\n", seat);
    } while (1); pressEnter(); } void reportProblem(void) { Issue list[MAX_ISSUES];
    Issue it; FILE *fp; int n = loadIssues(list, MAX_ISSUES);
    int bus = volunteerBusNow(); int i, maxId = 0, choice; time_t now;
    const char *types[5] = {"Bus_Delay", "Breakdown", "Overcrowded", "Accident_or_Emergency", "Other_Issue"};
    printf("\n--- Report a Problem ---\n"); if (bus == 0) {
        printf("\nNo bus is assigned to you yet. Please contact the admin.\n");
        pressEnter(); return; } if (n >= MAX_ISSUES) {
        printf("\nReport list is full! Please ask the admin to resolve old reports.\n");
        pressEnter(); return; } printf("\n1. Bus Delay\n"); printf("2. Breakdown\n");
    printf("3. Overcrowded\n"); printf("4. Accident or Emergency\n");
    printf("5. Other Issue\n");
    choice = readRange("\nChoose problem type (1-5): ", 1, 5);
    readLine("Describe the problem: ", it.text, MAX_TEXT); for (i = 0; i < n; i++)
        if (list[i].issueId > maxId) maxId = list[i].issueId; it.issueId = maxId + 1;
    it.busNumber = bus; it.volunteerId = currentVolunteer.volunteerId; it.status = 0;
    strcpy(it.type, types[choice - 1]); now = time(NULL);
    strftime(it.date, sizeof(it.date), "%Y-%m-%d %H:%M", localtime(&now));
    fp = fopen(ISSUE_FILE, "a"); if (fp == NULL) {
        printf("\nError: could not open %s\n", ISSUE_FILE); pressEnter(); return; }
    fprintf(fp, "%d|%d|%d|%s|%s|%d|%s\n", it.issueId, it.busNumber, it.volunteerId, it.date,
            it.type, it.status, it.text); fclose(fp);
    printf("\nProblem report submitted successfully. Report ID: %d\n", it.issueId);
    printf("The admin can see it, and students of Bus %d will get a notice.\n", bus);
    pressEnter(); } void viewMyProblemReports(void) { Issue all[MAX_ISSUES];
    Issue mine[MAX_ISSUES]; int n = loadIssues(all, MAX_ISSUES); int i, count = 0;
    printf("\n--- My Problem Reports ---\n"); for (i = 0; i < n; i++)
        if (all[i].volunteerId == currentVolunteer.volunteerId)
            mine[count++] = all[i]; if (count == 0)
        printf("\nYou have not reported any problem.\n"); else {
        printIssues(mine, count); printf("\nTotal reports: %d\n", count); }
    pressEnter(); } void volunteerPanel(void) { int choice; do { clearScreen();
        printf("\n========== VOLUNTEER PANEL ==========\n"); if (isVolunteerLoggedIn)
        { printf("Logged in as: "); printName(currentVolunteer.name);
            printf(" (ID %d)\n", currentVolunteer.volunteerId); } printf("\n");
        printf("1. Volunteer Login\n"); printf("2. Forgot Password\n");
        printf("3. My Profile (View / Update)\n");
        printf("4. Passenger List & Attendance\n");
        printf("5. Check Transport Card\n"); printf("6. Mark Boarding\n");
        printf("7. Report a Problem\n"); printf("8. My Problem Reports\n");
        printf("9. Back to Main Menu\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) {
        case 1: loginVolunteer();           break;
        case 2: forgotVolunteerPassword();  break;
        case 3: if (requireVolunteerLogin()) volunteerProfileMenu();    break;
        case 4: if (requireVolunteerLogin()) volunteerPassengerList();  break;
        case 5: if (requireVolunteerLogin()) checkTransportCard();      break;
        case 6: if (requireVolunteerLogin()) markBoarding();            break;
        case 7: if (requireVolunteerLogin()) reportProblem();           break;
        case 8: if (requireVolunteerLogin()) viewMyProblemReports();    break;
        case 9: if (isVolunteerLoggedIn) { logActivity("Logged out"); setActor("GUEST"); }
                isVolunteerLoggedIn = 0; break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 9); }
/* ================= FACULTY TRANSPORT MODULE ================= */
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
} Faculty; typedef struct { int busNo, capacity;
    char route[MAX_PLACE], pickup[MAX_PLACE], time[MAX_TIME]; } FacultyBus;
typedef struct { int bookingId, busNo, seatNo, status; char facultyId[MAX_ID];
} FacultyBooking; typedef struct { int tripId, busNo, capacity;
    char title[MAX_NAME], destination[MAX_PLACE], date[16], depart[MAX_TIME], ret[MAX_TIME];
    char createdByRole[12], createdById[MAX_ID]; } Picnic; typedef struct {
    int bookingId, tripId, status; /* 0 pending, 1 approved, 2 rejected, 3 cancelled */
    char role[12], userId[MAX_ID]; } PicnicBooking; Faculty currentFaculty;
int isFacultyLoggedIn = 0; int loadFaculty(Faculty a[], int max) {
    FILE *f=fopen(FACULTY_FILE,"r"); int n=0; if(!f) return 0;
    while(n<max && fscanf(f,"%14s %49s %29s %14s %19s",a[n].id,a[n].name,a[n].department,a[n].phone,a[n].password)==5) n++;
    fclose(f); return n; } int facultyExists(const char *id) {
    Faculty a[MAX_FACULTY]; int n=loadFaculty(a,MAX_FACULTY),i;
    for(i=0;i<n;i++) if(!strcmp(a[i].id,id)) return 1; return 0; }
void registerFaculty(void) { Faculty f; FILE *fp;
    printf("\n--- Faculty Registration ---\n"); readWord("Faculty ID: ",f.id,MAX_ID);
    if(facultyExists(f.id)){ printf("Faculty ID already exists.\n"); pressEnter(); return; }
    readWord("Name: ",f.name,MAX_NAME);
    readWord("Department: ",f.department,MAX_DEPT);
    do { printf("Phone (11 digits): "); scanf("%14s",f.phone); clearInputBuffer(); } while(!isValidPhone(f.phone));
    readPassword("Password (min 4 characters): ",f.password);
    fp=fopen(FACULTY_FILE,"a");
    if(!fp){ printf("Cannot open %s\n",FACULTY_FILE); pressEnter(); return; }
    fprintf(fp,"%s %s %s %s %s\n",f.id,f.name,f.department,f.phone,f.password); fclose(fp);
    printf("Faculty registration successful.\n"); pressEnter(); }
void facultyLogin(void) {
    Faculty a[MAX_FACULTY]; int n=loadFaculty(a,MAX_FACULTY),i,found=0; char id[MAX_ID],pw[MAX_PASS];
    printf("\n--- Faculty Login ---\nFaculty ID: "); scanf("%14s",id); clearInputBuffer();
    printf("Password: "); scanf("%19s",pw); clearInputBuffer();
    for(i=0;i<n;i++) if(!strcmp(a[i].id,id)&&!strcmp(a[i].password,pw)){currentFaculty=a[i];found=1;break;}
    if(found){isFacultyLoggedIn=1;setActor("FACULTY %s",id);printf("Welcome, ");printName(currentFaculty.name);printf("!\n");}
    else printf("Invalid Faculty ID or password.\n"); pressEnter(); }
int loadFacultyBuses(FacultyBus a[],int max){
    FILE*f=fopen(FACULTY_BUS_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %d %39s %39s %9s",&a[n].busNo,&a[n].capacity,a[n].route,a[n].pickup,a[n].time)==5)n++;
    fclose(f);return n; } void viewFacultyBuses(void){
    FacultyBus a[MAX_FBUS];int n=loadFacultyBuses(a,MAX_FBUS),i;
    printf("\n--- Faculty Bus Routes & Schedules ---\n");
    if(!n) printf("No faculty bus has been configured yet.\n");
    for(i=0;i<n;i++) printf("Bus %d | Capacity %d | %s | Pickup: %s | Time: %s\n",a[i].busNo,a[i].capacity,a[i].route,a[i].pickup,a[i].time);
    pressEnter(); } int loadFacultyBookings(FacultyBooking a[],int max){
    FILE*f=fopen(FACULTY_BOOK_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %14s %d %d %d",&a[n].bookingId,a[n].facultyId,&a[n].busNo,&a[n].seatNo,&a[n].status)==5)n++;
    fclose(f);return n; } void bookFacultyBus(void){
    FacultyBus buses[MAX_FBUS];FacultyBooking books[MAX_FBOOK],b;int bn=loadFacultyBuses(buses,MAX_FBUS),n=loadFacultyBookings(books,MAX_FBOOK),i,j,seat,maxid=0,chosen=-1,count;
    FILE*f;
    if(!isFacultyLoggedIn){printf("Please login as faculty first.\n");pressEnter();return;}
    for(i=0;i<n;i++)if(books[i].status==1&&!strcmp(books[i].facultyId,currentFaculty.id)){printf("You already have an active faculty bus booking.\n");pressEnter();return;}
    viewFacultyBuses(); /* Displays list and returns after Enter. */
    if(!bn){return;}
    printf("Enter faculty bus number: "); scanf("%d",&b.busNo); clearInputBuffer();
    for(i=0;i<bn;i++)if(buses[i].busNo==b.busNo)chosen=i;
    if(chosen<0){printf("Bus not found.\n");pressEnter();return;}
    count=0;for(i=0;i<n;i++)if(books[i].status==1&&books[i].busNo==b.busNo)count++;
    if(count>=buses[chosen].capacity){printf("This bus is full.\n");pressEnter();return;}
    for(seat=1;seat<=buses[chosen].capacity;seat++){int taken=0;for(j=0;j<n;j++)if(books[j].status==1&&books[j].busNo==b.busNo&&books[j].seatNo==seat)taken=1;if(!taken)break;}
    if(seat>buses[chosen].capacity){printf("No seat available.\n");pressEnter();return;}
    for(i=0;i<n;i++)if(books[i].bookingId>maxid)maxid=books[i].bookingId;
    b.bookingId=maxid+1;b.seatNo=seat;b.status=1;strcpy(b.facultyId,currentFaculty.id);
    f=fopen(FACULTY_BOOK_FILE,"a");if(!f){printf("Could not save booking.\n");pressEnter();return;}
    fprintf(f,"%d %s %d %d %d\n",b.bookingId,b.facultyId,b.busNo,b.seatNo,b.status);fclose(f);
    printf("Faculty bus seat booked. Bus %d, Seat %d.\n",b.busNo,b.seatNo);pressEnter();
} void viewFacultyBooking(void){
    FacultyBooking a[MAX_FBOOK];int n=loadFacultyBookings(a,MAX_FBOOK),i,found=0;
    if(!isFacultyLoggedIn){printf("Please login first.\n");pressEnter();return;}
    printf("\n--- My Faculty Bus Bookings ---\n");
    for(i=0;i<n;i++)if(!strcmp(a[i].facultyId,currentFaculty.id)){printf("Booking %d | Bus %d | Seat %d | %s\n",a[i].bookingId,a[i].busNo,a[i].seatNo,a[i].status?"Active":"Cancelled");found=1;}
    if(!found) printf("No booking found.\n"); pressEnter(); }
void facultyPanel(void){
    int c;do{clearScreen();printf("\n========== FACULTY PANEL ==========\n");
        if(isFacultyLoggedIn){printf("Logged in as: ");printName(currentFaculty.name);printf(" (%s)\n",currentFaculty.id);}
        printf("1. Faculty Registration\n2. Faculty Login\n3. View Faculty Bus Routes/Schedules\n4. Reserve Faculty Bus Seat\n5. My Booking History\n6. Create Picnic / Special Trip\n7. Apply for Picnic Bus\n8. My Picnic Applications\n9. Logout / Back\nChoice: ");c=readInt();
        switch(c){case 1:registerFaculty();break;case 2:facultyLogin();break;case 3:viewFacultyBuses();break;case 4:bookFacultyBus();break;case 5:viewFacultyBooking();break;case 6:if(isFacultyLoggedIn)createPicnicTrip("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 7:if(isFacultyLoggedIn)requestPicnicReservation("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 8:if(isFacultyLoggedIn)myPicnicReservations("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 9:isFacultyLoggedIn=0;setActor("GUEST");break;default:printf("Invalid choice.\n");pressEnter();}
    }while(c!=9); }
/* ================= PICNIC & SPECIAL TRIP RESERVATION ================= */
int loadPicnics(Picnic a[],int max){
    FILE *f=fopen(PICNIC_FILE,"r"); int n=0; char line[512]; if(!f) return 0;
    while(n<max && fgets(line,sizeof(line),f)){
        int got=sscanf(line,"%d %49s %39s %15s %9s %9s %d %d %11s %14s",
            &a[n].tripId,a[n].title,a[n].destination,a[n].date,a[n].depart,a[n].ret,
            &a[n].busNo,&a[n].capacity,a[n].createdByRole,a[n].createdById);
        if(got>=8){
            if(got<10){strcpy(a[n].createdByRole,"ADMIN");strcpy(a[n].createdById,"ADMIN");}
            n++; } } fclose(f); return n; }
int loadPicnicBookings(PicnicBooking a[],int max){
    FILE*f=fopen(PICNIC_BOOK_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %d %11s %14s %d",&a[n].bookingId,&a[n].tripId,a[n].role,a[n].userId,&a[n].status)==5)n++;
    fclose(f);return n; } void createPicnicTrip(const char *role,const char *userId){
    Picnic a[MAX_TRIPS],p; int n=loadPicnics(a,MAX_TRIPS),i,maxid=0; FILE *f;
    if(n>=MAX_TRIPS){printf("Trip list is full.\n");pressEnter();return;}
    for(i=0;i<n;i++) if(a[i].tripId>maxid) maxid=a[i].tripId; p.tripId=maxid+1;
    printf("\n--- Create Picnic / Special Trip ---\n");
    readWord("Trip title (use underscores): ",p.title,MAX_NAME);
    readWord("Destination: ",p.destination,MAX_PLACE);
    readWord("Date (YYYY-MM-DD): ",p.date,16);
    readTime("Departure time (HH:MM): ",p.depart);
    readTime("Return time (HH:MM): ",p.ret);
    p.busNo=readRange("Required / assigned bus number: ",1,9999);
    p.capacity=readRange("Expected seat capacity: ",1,60);
    strcpy(p.createdByRole,role); strncpy(p.createdById,userId,sizeof(p.createdById)-1); p.createdById[sizeof(p.createdById)-1]='\0';
    f=fopen(PICNIC_FILE,"a"); if(!f){printf("Could not save trip.\n");pressEnter();return;}
    fprintf(f,"%d %s %s %s %s %s %d %d %s %s\n",p.tripId,p.title,p.destination,p.date,p.depart,p.ret,p.busNo,p.capacity,p.createdByRole,p.createdById);
    fclose(f);
    printf("Trip proposal #%d created successfully by %s. Students can now apply; Admin will review applications.\n",p.tripId,role);
    pressEnter(); }
void adminCreatePicnic(void){ createPicnicTrip("ADMIN","ADMIN"); }
void viewPicnicTrips(void){ Picnic a[MAX_TRIPS];int n=loadPicnics(a,MAX_TRIPS),i;
    printf("\n--- Available Picnic / Special Trips ---\n");
    if(!n)printf("No trips available.\n");
    for(i=0;i<n;i++)printf("Trip %d | %s | %s | %s | %s-%s | Bus %d | Seats %d | Created by: %s %s\n",a[i].tripId,a[i].title,a[i].destination,a[i].date,a[i].depart,a[i].ret,a[i].busNo,a[i].capacity,a[i].createdByRole,a[i].createdById);
    pressEnter(); }
void requestPicnicReservation(const char *role,const char *userId){
    Picnic trips[MAX_TRIPS];PicnicBooking bks[MAX_PBOOK],b;int tn=loadPicnics(trips,MAX_TRIPS),n=loadPicnicBookings(bks,MAX_PBOOK),i,id=-1,count=0,maxid=0;FILE*f;
    if(!tn){printf("No picnic/special trip is available.\n");pressEnter();return;}
    for(i=0;i<tn;i++)printf("Trip %d | %s | %s | %s | Capacity %d\n",trips[i].tripId,trips[i].title,trips[i].destination,trips[i].date,trips[i].capacity);
    id=readRange("Select Trip ID: ",1,999999);
    for(i=0;i<tn;i++)if(trips[i].tripId==id)break;
    if(i==tn){printf("Trip not found.\n");pressEnter();return;} {int tripIndex=i;
    for(i=0;i<n;i++){
        if(bks[i].tripId==id&&bks[i].status!=2&&bks[i].status!=3)count++;
        if(bks[i].tripId==id&&!strcmp(bks[i].role,role)&&!strcmp(bks[i].userId,userId)&&bks[i].status!=2&&bks[i].status!=3){printf("You already have a pending/approved request for this trip.\n");pressEnter();return;}
        if(bks[i].bookingId>maxid)maxid=bks[i].bookingId; }
    if(count>=trips[tripIndex].capacity){printf("Trip is full; no more reservations can be accepted.\n");pressEnter();return;}
    }
    b.bookingId=maxid+1;b.tripId=id;b.status=0;strcpy(b.role,role);strcpy(b.userId,userId);
    f=fopen(PICNIC_BOOK_FILE,"a");if(!f){printf("Could not save reservation.\n");pressEnter();return;}
    fprintf(f,"%d %d %s %s %d\n",b.bookingId,b.tripId,b.role,b.userId,b.status);fclose(f);
    printf("Reservation request submitted. Status: Pending Admin Approval.\n");pressEnter();
} void myPicnicReservations(const char *role,const char *userId){
    PicnicBooking a[MAX_PBOOK];int n=loadPicnicBookings(a,MAX_PBOOK),i,found=0;
    for(i=0;i<n;i++)if(!strcmp(a[i].role,role)&&!strcmp(a[i].userId,userId)){printf("Request %d | Trip %d | Status: %s\n",a[i].bookingId,a[i].tripId,a[i].status==0?"Pending":a[i].status==1?"Approved":a[i].status==2?"Rejected":"Cancelled");found=1;}
    if(!found) printf("No picnic reservation found.\n"); pressEnter(); }
void managePicnicReservations(void){
    PicnicBooking a[MAX_PBOOK]; Picnic trips[MAX_TRIPS]; int tn=loadPicnics(trips,MAX_TRIPS),n=loadPicnicBookings(a,MAX_PBOOK),i,j,id,pos=-1,action;FILE*f;
    printf("\n--- Picnic Reservation Requests ---\n");
    if(!n){printf("No requests found.\n");pressEnter();return;} for(i=0;i<n;i++){
        printf("\nApplication %d | Applicant: %s %s | Status: %s\n",a[i].bookingId,a[i].role,a[i].userId,a[i].status==0?"Pending":a[i].status==1?"Approved":a[i].status==2?"Rejected":"Cancelled");
        for(j=0;j<tn;j++) if(trips[j].tripId==a[i].tripId){
            printf("  Trip: %s | Destination: %s | Date: %s | Time: %s-%s | Bus: %d | Capacity: %d\n",trips[j].title,trips[j].destination,trips[j].date,trips[j].depart,trips[j].ret,trips[j].busNo,trips[j].capacity);
            printf("  Trip created by: %s %s\n",trips[j].createdByRole,trips[j].createdById); break;
        } } id=readRange("Request ID to process (0=back): ",0,999999);if(!id)return;
    for(i=0;i<n;i++)if(a[i].bookingId==id)pos=i;
    if(pos<0||a[pos].status!=0){printf("Pending request not found.\n");pressEnter();return;}
    action=readRange("1. Approve  2. Reject: ",1,2);a[pos].status=(action==1)?1:2;
    f=fopen(PICNIC_BOOK_FILE,"w");if(!f){printf("Could not update requests.\n");pressEnter();return;}
    for(i=0;i<n;i++)fprintf(f,"%d %d %s %s %d\n",a[i].bookingId,a[i].tripId,a[i].role,a[i].userId,a[i].status);
    fclose(f);printf("Reservation request updated.\n");pressEnter(); }
void manageFacultyBuses(void){
    FacultyBus a[MAX_FBUS],b;int n=loadFacultyBuses(a,MAX_FBUS),c,i,pos=-1;FILE*f;
    do{
        printf("\n--- Faculty Bus Management ---\n1. Add Faculty Bus\n2. View Faculty Buses\n3. Delete Faculty Bus\n4. Back\nChoice: ");c=readInt();
        if(c==1){ if(n>=MAX_FBUS){printf("Faculty bus list full.\n");continue;}
            b.busNo=readRange("Bus number: ",1,9999);
            for(i=0;i<n;i++)if(a[i].busNo==b.busNo)pos=i;
            if(pos>=0){printf("Bus already exists.\n");pos=-1;continue;}
            b.capacity=readRange("Seat capacity: ",1,60);readWord("Route (underscores for spaces): ",b.route,MAX_PLACE);
            readWord("Pickup location: ",b.pickup,MAX_PLACE);readTime("Departure time: ",b.time);
            a[n++]=b;f=fopen(FACULTY_BUS_FILE,"w");if(!f){printf("File error.\n");n--;continue;}
            for(i=0;i<n;i++)fprintf(f,"%d %d %s %s %s\n",a[i].busNo,a[i].capacity,a[i].route,a[i].pickup,a[i].time);
            fclose(f);printf("Faculty bus added.\n");
        }else if(c==2){for(i=0;i<n;i++)printf("Bus %d | %s | %s | %s | Capacity %d\n",a[i].busNo,a[i].route,a[i].pickup,a[i].time,a[i].capacity);}
        else if(c==3){int bus=readRange("Bus number to delete: ",1,9999);pos=-1;for(i=0;i<n;i++)if(a[i].busNo==bus)pos=i;
            if(pos<0)printf("Bus not found.\n");else{for(i=pos;i<n-1;i++)a[i]=a[i+1];n--;f=fopen(FACULTY_BUS_FILE,"w");if(f){for(i=0;i<n;i++)fprintf(f,"%d %d %s %s %s\n",a[i].busNo,a[i].capacity,a[i].route,a[i].pickup,a[i].time);fclose(f);printf("Bus deleted.\n");}else printf("File error.\n");}}
        else if(c!=4)printf("Invalid choice.\n"); }while(c!=4); pressEnter(); }
void picnicManagementMenu(void){
    int c;do{printf("\n--- Picnic & Special Trip Management ---\n1. Create Trip\n2. View Trips\n3. View/Approve/Deny Picnic Bus Applications\n4. Back\nChoice: ");c=readInt();
        switch(c){case 1:adminCreatePicnic();break;case 2:viewPicnicTrips();break;case 3:managePicnicReservations();break;case 4:break;default:printf("Invalid choice.\n");pressEnter();}
    }while(c!=4); } int adminLogin(void) { char username[30], password[30];
    int attempts; for (attempts = 1; attempts <= 3; attempts++) {
        printf("\n--- Admin Login (Attempt %d of 3) ---\n", attempts);
        printf("Username: "); scanf("%29s", username); printf("Password: ");
        scanf("%29s", password); clearInputBuffer();
        if (strcmp(username, ADMIN_USER) == 0 && strcmp(password, ADMIN_PASS) == 0) {
            setActor("ADMIN"); printf("\nLogin successful!\n"); return 1; }
        setActor("GUEST (tried %s)", username);
        printf("Wrong username or password.\n"); setActor("GUEST"); }
    printf("\nToo many failed attempts. Returning to main menu.\n"); return 0; }
void adminPanel(void) { int choice; if (!adminLogin()) return; do { clearScreen();
        printf("\n========== ADMIN PANEL ==========\n"); printDashboard();
        printf("\n"); printf("1. Manage Students\n"); printf("2. Manage Drivers\n");
        printf("3. Manage Buses\n"); printf("4. Manage Routes\n");
        printf("5. Manage Schedules\n"); printf("6. Manage Bookings\n");
        printf("7. Manage Payments\n"); printf("8. Manage Complaints\n");
        printf("9. View Reports\n"); printf("10. Manage Volunteers\n");
        printf("11. Manage Faculty Buses\n");
        printf("12. Picnic & Special Trip Management\n");
        printf("13. Logout / Back to Main Menu\n"); printf("\nEnter Your Choice: ");
        choice = readInt(); switch (choice) {
        case 1: manageStudents();                break;
        case 2: manageDrivers();                break;
        case 3: manageBuses();                  break;
        case 4: manageRoutes();                  break;
        case 5: manageSchedules();               break;
        case 6: manageBookings();                break;
        case 7: managePayments();                break;
        case 8: manageComplaints();             break;
        case 9: viewReports();                  break;
        case 10: manageVolunteers();             break;
        case 11: manageFacultyBuses();          break;
        case 12: picnicManagementMenu();        break;
        case 13: logActivity("Logged out"); setActor("GUEST"); break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 13); } int main(void) { int choice;
#ifdef _WIN32
    system("title DIU Smart Transport Management System");
#endif
    loadSemester(); do { clearScreen(); printBanner(); printf("1. Student Panel\n");
        printf("2. Driver Panel\n"); printf("3. Admin Panel\n");
        printf("4. Volunteer Panel\n"); printf("5. Faculty Panel\n");
        printf("6. Exit\n"); printf("\nEnter Your Choice: "); choice = readInt();
        switch (choice) { case 1: studentPanel(); break;
        case 2: driverPanel();  break; case 3: adminPanel();   break;
        case 4: volunteerPanel(); break; case 5: facultyPanel(); break;
        case 6: printf("\nThank you for using the system. Goodbye!\n"); break;
        default: printf("\nInvalid choice! Please enter 1-6.\n"); pressEnter(); }
    } while (choice != 6); return 0; }
