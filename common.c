#include "common.h"

char currentSemester[MAX_SEM] = "";
static int uiIsTerminal(void);
static void uiSetColor(int color);
static int uiHasAny(const char *text, const char *words[]);
static int uiPickColor(const char *fmt);
static int uiShouldLog(const char *fmt);

static char logActor[60] = "GUEST";

/* these need the real printf */
#undef printf

static int uiIsTerminal(void) {
#ifdef _WIN32
    return _isatty(_fileno(stdout));
#else
    return isatty(fileno(stdout));
#endif
}

static void uiSetColor(int color) { if (!uiIsTerminal()) return;
#ifdef _WIN32
    { static const WORD attr[] = {7, 10, 12, 14, 11, 15};
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attr[color]); }
#else
    {
        static const char *code[] = {"\033[0m", "\033[92m", "\033[91m", "\033[93m", "\033[96m", "\033[97m"};
        fputs(code[color], stdout); }
#endif
}

static int uiHasAny(const char *text, const char *words[]) { int i;
    for (i = 0; words[i] != NULL; i++) if (strstr(text, words[i]) != NULL) return 1;
    return 0; }

static int uiPickColor(const char *fmt) {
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

void setActor(const char *fmt, ...) { va_list ap;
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
    return uiHasAny(fmt, words); }

int uiPrintf(const char *fmt, ...) { va_list ap;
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
    (void)rc; }

void printBanner(void) { uiSetColor(UI_YELLOW);
    fputs("\n        ______________________________\n"
          "       |  ____  ____  ____  ____  ___ |\n"
          "       | |____||____||____||____||___||\n"
          "       |___(o)____________________(o)_|\n\n", stdout);
    uiSetColor(UI_CYAN);
    fputs("   +-----------------------------------------+\n   |  DIU SMART TRANSPORT MANAGEMENT SYSTEM  |\n   +-----------------------------------------+\n\n", stdout);
    uiSetColor(UI_DEFAULT); }

void clearInputBuffer(void) { int c; while ((c = getchar()) != '\n' && c != EOF) ;
    if (c == EOF) exit(0); }

int readInt(void) { int value, ok;
    while ((ok = scanf("%d", &value)) != 1) { if (ok == EOF) exit(0);
        clearInputBuffer(); printf("Invalid input! Please enter a number: "); }
    clearInputBuffer(); return value; }

void pressEnter(void) { int c;
    printf("\nPress Enter to continue..."); c = getchar();
    while (c != '\n' && c != EOF) c = getchar(); clearScreen(); }

void comingSoon(const char *feature) {
    printf("\n[%s] will be built in a later step.\n", feature); pressEnter(); }

int readRange(const char *prompt, int min, int max) { int value; do {
        printf("%s", prompt); value = readInt(); if (value < min || value > max)
            printf("Please enter a number between %d and %d.\n", min, max);
    } while (value < min || value > max); return value; }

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
                *end = '_'; return; } }

void spaced(const char *src, char *dst) {
    int i; for (i = 0; src[i] != '\0'; i++) dst[i] = (src[i] == '_') ? ' ' : src[i];
    dst[i] = '\0'; }

void printName(const char *text) { int i;
    for (i = 0; text[i] != '\0'; i++) putchar(text[i] == '_' ? ' ' : text[i]); }

int isValidPhone(const char *phone) { int i; if (strlen(phone) != 11) return 0;
    for (i = 0; phone[i] != '\0'; i++) if (!isdigit((unsigned char)phone[i]))
            return 0; return 1; }

int parseStudentLine(const char *line, Student *s) {
    int got = sscanf(line, "%14s %49s %29s %14s %19s %11s",
                     s->studentId, s->name, s->department, s->phone, s->password, s->gender);
    if (got == 5) strcpy(s->gender, "Not_set"); return got >= 5; }

const char *genderShown(const char *raw) { static char buf[MAX_GENDER + 2];
    spaced(raw, buf); return buf; }

int loadBuses(Bus list[], int max) { FILE *fp = fopen(BUS_FILE, "r"); int n = 0;
    if (fp == NULL) return 0; while (n < max && fscanf(fp, "%d %d %d",
                             &list[n].busNumber, &list[n].capacity, &list[n].driverId) == 3)
        n++; fclose(fp); return n; }

int findBus(Bus list[], int n, int busNumber) { int i;
    for (i = 0; i < n; i++) if (list[i].busNumber == busNumber) return i; return -1;
}

int loadRoutes(Route list[], int max) { FILE *fp = fopen(ROUTE_FILE, "r"); int n = 0;
    if (fp == NULL) return 0; while (n < max && fscanf(fp, "%d %39s %39s %39s %f",
                             &list[n].routeId, list[n].startPoint, list[n].destination,
                             list[n].pickupLocation, &list[n].semesterFee) == 5) n++;
    fclose(fp); return n; }

int findRoute(Route list[], int n, int routeId) { int i;
    for (i = 0; i < n; i++) if (list[i].routeId == routeId) return i; return -1; }

void printRouteTable(Route list[], int n) { int i;
    char a[MAX_PLACE], b[MAX_PLACE], c[MAX_PLACE];
    printf("\n%-5s %-16s %-14s %-20s %-10s\n", "ID", "Starting Point", "Destination", "Pickup Location", "Fee (BDT)");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) { spaced(list[i].startPoint, a);
        spaced(list[i].destination, b); spaced(list[i].pickupLocation, c);
        printf("%-5d %-16s %-14s %-20s %-10.2f\n", list[i].routeId, a, b, c, list[i].semesterFee);
    } }

void viewRoutes(void) { Route list[MAX_ROUTES]; int n = loadRoutes(list, MAX_ROUTES);
    printf("\n--- Available Routes ---\n"); if (n == 0)
        printf("\nNo route found yet.\n"); else { printRouteTable(list, n);
        printf("\nTotal routes: %d\n", n); } pressEnter(); }

int isValidTime(const char *t) { int h, m, i; if (strlen(t) != 5 || t[2] != ':')
        return 0; for (i = 0; i < 5; i++)
        if (i != 2 && !isdigit((unsigned char)t[i])) return 0;
    h = (t[0] - '0') * 10 + (t[1] - '0'); m = (t[3] - '0') * 10 + (t[4] - '0');
    return (h <= 23 && m <= 59); }

void readTime(const char *prompt, char *dest) {
    char t[MAX_TIME]; while (1) { printf("%s", prompt); if (scanf("%9s", t) != 1) {
            strcpy(dest, "00:00"); return; } clearInputBuffer(); if (isValidTime(t))
            break;
        printf("Invalid time! Use 24-hour format HH:MM (example 07:30 or 16:45).\n");
    } strcpy(dest, t); }

void formatTime(const char *t, char *out) {
    int h = 0, m = 0; sscanf(t, "%d:%d", &h, &m);
    sprintf(out, "%d:%02d %s", (h % 12 == 0) ? 12 : h % 12, m, (h >= 12) ? "PM" : "AM");
}

int loadSchedules(Schedule list[], int max) { FILE *fp = fopen(SCHEDULE_FILE, "r");
    int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %d %d %d %9s %9s %9s",
                             &list[n].scheduleId, &list[n].busNumber, &list[n].routeId,
                             &list[n].driverId, list[n].pickupTime,
                             list[n].departureTime, list[n].returnTime) == 7) n++;
    fclose(fp); return n; }

int findScheduleByBus(Schedule list[], int n, int busNumber) { int i;
    for (i = 0; i < n; i++) if (list[i].busNumber == busNumber) return i; return -1;
}

void printScheduleTable(Schedule list[], int n) { Route routes[MAX_ROUTES];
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

void viewSchedules(void) { Schedule list[MAX_SCHEDULES];
    int n = loadSchedules(list, MAX_SCHEDULES); printf("\n--- Bus Schedule ---\n");
    if (n == 0) printf("\nNo schedule found yet.\n"); else {
        printScheduleTable(list, n); printf("\nTotal schedules: %d\n", n); }
    pressEnter(); }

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

int countBooked(Booking list[], int n, int busNumber) { int i, count = 0;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && list[i].busNumber == busNumber) count++;
    return count; }

int findActiveBooking(Booking list[], int n, const char *studentId) { int i;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && strcmp(list[i].studentId, studentId) == 0)
            return i; return -1; }

int saveBookings(Booking list[], int n) { int i; FILE *fp = fopen(BOOKING_FILE, "w");
    if (fp == NULL) return 0; for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %d %d %d %d\n", list[i].bookingId, list[i].studentId,
                list[i].routeId, list[i].busNumber, list[i].seatNumber, list[i].status);
    fclose(fp); return 1; }

void autoSemester(char *out) {
    time_t now = time(NULL); struct tm *t = localtime(&now);
    const char *name = (t->tm_mon < 4) ? "Spring" : (t->tm_mon < 8) ? "Summer" : "Fall";
    sprintf(out, "%s_%d", name, t->tm_year + 1900); }

void loadSemester(void) {
    char buf[MAX_SEM]; FILE *fp = fopen(SEMESTER_FILE, "r");
    if (fp != NULL && fscanf(fp, "%19s", buf) == 1) strcpy(currentSemester, buf);
    else autoSemester(currentSemester); if (fp != NULL) fclose(fp); }

const char *semesterShown(const char *raw) { static char buf[MAX_SEM + 2];
    spaced(raw, buf); return buf; }

int loadPayments(Payment list[], int max) {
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

int loadStudents(Student list[], int max) { FILE *fp = fopen(STUDENT_FILE, "r");
    char line[200]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (parseStudentLine(line, &list[n])) n++; fclose(fp); return n; }

int saveStudents(Student list[], int n) { int i; FILE *fp = fopen(STUDENT_FILE, "w");
    if (fp == NULL) return 0; for (i = 0; i < n; i++)
        fprintf(fp, "%s %s %s %s %s %s\n", list[i].studentId, list[i].name,
                list[i].department, list[i].phone, list[i].password, list[i].gender);
    fclose(fp); return 1; }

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
                *end = '/'; return; } }

int loadComplaints(Complaint list[], int max)
{ FILE *fp = fopen(COMPLAINT_FILE, "r"); char line[400]; int n = 0; if (fp == NULL)
        return 0; while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%14[^|]|%49[^|]|%d|%199[^\n]", &list[n].complaintId,
                   list[n].studentId, list[n].type, &list[n].status, list[n].message) == 5)
            n++; fclose(fp); return n; }

int findComplaint(Complaint list[], int n, int id) { int i; for (i = 0; i < n; i++)
        if (list[i].complaintId == id) return i; return -1; }

int loadComments(Comment list[], int max) { FILE *fp = fopen(COMMENT_FILE, "r");
    char line[400]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%d|%7[^|]|%19[^|]|%199[^\n]", &list[n].commentId, &list[n].complaintId,
                   list[n].role, list[n].date, list[n].text) == 5) n++; fclose(fp);
    return n; }

void addComment(int complaintId, const char *role, const char *text)
{ Comment list[MAX_COMMENTS]; int n = loadComments(list, MAX_COMMENTS);
    int i, maxId = 0; char date[20]; time_t now = time(NULL); FILE *fp;
    for (i = 0; i < n; i++) if (list[i].commentId > maxId) maxId = list[i].commentId;
    strftime(date, sizeof(date), "%Y-%m-%d %H:%M", localtime(&now));
    fp = fopen(COMMENT_FILE, "a"); if (fp == NULL) return;
    fprintf(fp, "%d|%d|%s|%s|%s\n", maxId + 1, complaintId, role, date, text);
    fclose(fp); }

int countComments(Comment list[], int n, int complaintId) {
    int i, count = 0; for (i = 0; i < n; i++) if (list[i].complaintId == complaintId)
            count++; return count; }

void printCommentsOf(Comment list[], int n, int complaintId) { int i;
    for (i = 0; i < n; i++) if (list[i].complaintId == complaintId)
            printf("   > [%s, %s] %s\n", list[i].role, list[i].date, list[i].text); }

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

void cardNumber(int paymentId, char *out) { sprintf(out, "TC%04d", paymentId); }

int loadVolunteers(Volunteer list[], int max) {
    FILE *fp = fopen(VOLUNTEER_FILE, "r"); int n = 0; if (fp == NULL) return 0;
    while (n < max && fscanf(fp, "%d %49s %14s %19s %d", &list[n].volunteerId, list[n].name,
                             list[n].phone, list[n].password, &list[n].busNumber) == 5)
        n++; fclose(fp); return n; }

int saveVolunteers(Volunteer list[], int n) {
    int i; FILE *fp = fopen(VOLUNTEER_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %s %s %d\n", list[i].volunteerId, list[i].name,
                list[i].phone, list[i].password, list[i].busNumber); fclose(fp);
    return 1; }

int findVolunteer(Volunteer list[], int n, int id) { int i;
    for (i = 0; i < n; i++) if (list[i].volunteerId == id) return i; return -1; }

int loadIssues(Issue list[], int max) { FILE *fp = fopen(ISSUE_FILE, "r");
    char line[400]; int n = 0; if (fp == NULL) return 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%d|%d|%19[^|]|%29[^|]|%d|%199[^\n]", &list[n].issueId, &list[n].busNumber,
                   &list[n].volunteerId, list[n].date, list[n].type, &list[n].status, list[n].text) == 7)
            n++; fclose(fp); return n; }

void printIssues(Issue list[], int n) { int i;
    char type[30]; for (i = 0; i < n; i++) { spaced(list[i].type, type);
        printf("\n[Report %d] Bus %d | Volunteer %d | %s | %s | %s\n", list[i].issueId,
               list[i].busNumber, list[i].volunteerId, list[i].date, type,
               list[i].status == 1 ? "Resolved" : "Open");
        printf("   \"%s\"\n", list[i].text); } }

void todayString(char *out) {
    time_t now = time(NULL); strftime(out, 12, "%Y-%m-%d", localtime(&now)); }

int boardedToday(int bus, const char *studentId, char *timeOut) {
    FILE *fp = fopen(ATTENDANCE_FILE, "r");
    char line[100], today[12], d[12], t[8], sid[MAX_ID]; int b, found = 0;
    if (fp == NULL) return 0; todayString(today);
    while (fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%11s %7s %d %14s", d, t, &b, sid) == 4 &&
            b == bus && strcmp(d, today) == 0 && strcmp(sid, studentId) == 0) {
            found = 1; if (timeOut != NULL) strcpy(timeOut, t); break; } fclose(fp);
    return found; }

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

int loadFacultyBuses(FacultyBus a[],int max){
    FILE*f=fopen(FACULTY_BUS_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %d %39s %39s %9s",&a[n].busNo,&a[n].capacity,a[n].route,a[n].pickup,a[n].time)==5)n++;
    fclose(f);return n; }
