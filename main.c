/*
 * DIU Student Transport Management System
 * Single-file C console application for VS Code (GCC/MinGW).
 *
 * Demo accounts:
 *   Admin:   username=admin    password=admin123
 *   Student: username=S1001    password=pass123
 *   Driver:  username=D1001    password=pass123
 *
 * Data is saved in .dat files in the same folder as the executable.
 * Payments are simulated; this is not a real online payment gateway.
 * Driver notifications are shown in the console when the driver logs in;
 * background/mobile push notifications require a server and notification service.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROUTE_FILE    "routes.dat"
#define PAYMENT_FILE  "payments.dat"
#define SCHEDULE_FILE "schedules.dat"
#define MAX_TEXT 100

typedef struct {
    int id;
    char name[MAX_TEXT];
    char start[MAX_TEXT];
    char destination[MAX_TEXT];
    double semesterFee;
    int active;
} Route;

typedef struct {
    char studentId[30];
    char semester[30];
    int routeId;
    double amount;
    char status[20];
    char dateTime[30];
    char transactionId[40];
} Payment;

typedef struct {
    char date[20];              /* YYYY-MM-DD */
    char driverId[30];
    char busNumber[30];
    int routeId;
    char pickupTime[20];
    char campusArrival[20];
    char returnDeparture[20];
    char expectedReturn[20];
    char status[20];
} Schedule;

static void trimNewline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
}

static int readInt(const char *prompt) {
    char buffer[80];
    char *end;
    long value;
    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);
        if (buffer[0] != '\0' && *end == '\0') return (int)value;
        printf("Invalid input. Please enter a number.\n");
    }
}

static double readDouble(const char *prompt) {
    char buffer[80];
    char *end;
    double value;
    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        value = strtod(buffer, &end);
        if (buffer[0] != '\0' && *end == '\0' && value >= 0) return value;
        printf("Invalid amount. Please enter a valid non-negative number.\n");
    }
}

static void currentDateTime(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(buffer, size, "%Y-%m-%d %H:%M", local);
    else snprintf(buffer, size, "Unknown");
}

static void currentDate(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(buffer, size, "%Y-%m-%d", local);
    else snprintf(buffer, size, "Unknown");
}

static int routeExists(int id) {
    FILE *fp = fopen(ROUTE_FILE, "rb");
    Route r;
    if (!fp) return 0;
    while (fread(&r, sizeof(Route), 1, fp) == 1) {
        if (r.id == id && r.active) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static int getRouteById(int id, Route *out) {
    FILE *fp = fopen(ROUTE_FILE, "rb");
    Route r;
    if (!fp) return 0;
    while (fread(&r, sizeof(Route), 1, fp) == 1) {
        if (r.id == id && r.active) {
            if (out) *out = r;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static void initializeRoutes(void) {
    FILE *fp = fopen(ROUTE_FILE, "rb");
    if (fp) {
        fclose(fp);
        return;
    }

    fp = fopen(ROUTE_FILE, "wb");
    if (!fp) {
        printf("Warning: Could not create route data file.\n");
        return;
    }

    Route initial[] = {
        {1, "Mirpur Route", "Mirpur", "DIU Campus", 8000.0, 1},
        {2, "Uttara Route", "Uttara", "DIU Campus", 10000.0, 1},
        {3, "Mohammadpur Route", "Mohammadpur", "DIU Campus", 7000.0, 1},
        {4, "Gazipur Route", "Gazipur", "DIU Campus", 15000.0, 1}
    };
    fwrite(initial, sizeof(Route), sizeof(initial) / sizeof(initial[0]), fp);
    fclose(fp);
}

static void pauseScreen(void) {
    char temp[8];
    printf("\nPress Enter to continue...");
    fgets(temp, sizeof(temp), stdin);
}

static void printRoutes(void) {
    FILE *fp = fopen(ROUTE_FILE, "rb");
    Route r;
    int found = 0;
    printf("\n================ AVAILABLE BUS ROUTES ================\n");
    printf("%-8s %-24s %-18s %-18s %-12s\n",
           "Route ID", "Route Name", "Starting Point", "Destination", "Fee (BDT)");
    printf("--------------------------------------------------------------------------\n");
    if (!fp) {
        printf("No route data found.\n");
        return;
    }
    while (fread(&r, sizeof(Route), 1, fp) == 1) {
        if (r.active) {
            printf("%-8d %-24s %-18s %-18s ৳%-11.2f\n",
                   r.id, r.name, r.start, r.destination, r.semesterFee);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No active routes available.\n");
}

static void addRoute(void) {
    FILE *fp = fopen(ROUTE_FILE, "ab");
    Route r;
    if (!fp) {
        printf("Error opening route file.\n");
        return;
    }
    printf("\n--- Add New Route ---\n");
    r.id = readInt("Enter a new Route ID: ");
    if (r.id <= 0 || routeExists(r.id)) {
        printf("Invalid or already active Route ID.\n");
        fclose(fp);
        return;
    }
    readLine("Route name: ", r.name, sizeof(r.name));
    readLine("Starting point: ", r.start, sizeof(r.start));
    readLine("Destination: ", r.destination, sizeof(r.destination));
    r.semesterFee = readDouble("Semester fee (BDT): ");
    r.active = 1;
    if (fwrite(&r, sizeof(Route), 1, fp) == 1)
        printf("Route added successfully.\n");
    else
        printf("Could not save route.\n");
    fclose(fp);
}

static int hasPaid(const char *studentId, const char *semester) {
    FILE *fp = fopen(PAYMENT_FILE, "rb");
    Payment p;
    if (!fp) return 0;
    while (fread(&p, sizeof(Payment), 1, fp) == 1) {
        if (strcmp(p.studentId, studentId) == 0 &&
            strcmp(p.semester, semester) == 0 &&
            strcmp(p.status, "SUCCESSFUL") == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static void makePayment(const char *studentId) {
    char semester[30];
    int routeId;
    Route route;
    Payment p;
    FILE *fp;

    printRoutes();
    readLine("\nEnter semester (e.g., Fall 2026): ", semester, sizeof(semester));
    if (semester[0] == '\0') {
        printf("Semester cannot be empty.\n");
        return;
    }
    if (hasPaid(studentId, semester)) {
        printf("A successful transport payment already exists for this semester.\n");
        printf("Please contact the Transport Office if you need to change your route.\n");
        return;
    }

    routeId = readInt("Enter the Route ID you want to select: ");
    if (!getRouteById(routeId, &route)) {
        printf("Invalid route ID or route is inactive.\n");
        return;
    }

    printf("\nPayment Summary\n");
    printf("Student ID : %s\n", studentId);
    printf("Semester   : %s\n", semester);
    printf("Route      : %s\n", route.name);
    printf("Fee        : BDT %.2f\n", route.semesterFee);
    printf("\nThis is a DEMO payment simulation, not a real online payment.\n");
    {
        char confirm[10];
        readLine("Simulate successful payment? (y/n): ", confirm, sizeof(confirm));
        if (strcmp(confirm, "y") != 0 && strcmp(confirm, "Y") != 0) {
            printf("Payment cancelled. No successful payment was recorded.\n");
            return;
        }
    }

    memset(&p, 0, sizeof(p));
    snprintf(p.studentId, sizeof(p.studentId), "%s", studentId);
    snprintf(p.semester, sizeof(p.semester), "%s", semester);
    p.routeId = route.id;
    p.amount = route.semesterFee;
    snprintf(p.status, sizeof(p.status), "SUCCESSFUL");
    currentDateTime(p.dateTime, sizeof(p.dateTime));
    snprintf(p.transactionId, sizeof(p.transactionId), "DEMO-%ld", (long)time(NULL));

    fp = fopen(PAYMENT_FILE, "ab");
    if (!fp) {
        printf("Error saving payment record.\n");
        return;
    }
    if (fwrite(&p, sizeof(Payment), 1, fp) == 1) {
        printf("\nPayment successful (simulated)!\n");
        printf("Transaction ID: %s\n", p.transactionId);
        printf("Receipt: Student %s | %s | %s | BDT %.2f\n",
               p.studentId, p.semester, route.name, p.amount);
    } else {
        printf("Could not save payment record.\n");
    }
    fclose(fp);
}

static void studentPaymentHistory(const char *studentId) {
    FILE *fp = fopen(PAYMENT_FILE, "rb");
    Payment p;
    int found = 0;
    printf("\n================ PAYMENT HISTORY ================\n");
    if (!fp) {
        printf("No payment history found.\n");
        return;
    }
    while (fread(&p, sizeof(Payment), 1, fp) == 1) {
        if (strcmp(p.studentId, studentId) == 0) {
            Route r;
            const char *routeName = "Unknown route";
            if (getRouteById(p.routeId, &r)) routeName = r.name;
            printf("Semester: %s | Route: %s | Amount: BDT %.2f\n",
                   p.semester, routeName, p.amount);
            printf("Status: %s | Date: %s | Transaction: %s\n\n",
                   p.status, p.dateTime, p.transactionId);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No payment records for this student.\n");
}

static void studentMenu(void) {
    int choice;
    char studentId[30];
    char password[50];
    printf("\n========== STUDENT LOGIN ==========\n");
    readLine("Student ID: ", studentId, sizeof(studentId));
    readLine("Password: ", password, sizeof(password));
    if (strcmp(studentId, "S1001") != 0 || strcmp(password, "pass123") != 0) {
        printf("Invalid student credentials. Demo: S1001 / pass123\n");
        return;
    }

    do {
        printf("\n========== STUDENT PORTAL ==========\n");
        printf("Welcome, DIU Student (%s)\n", studentId);
        printf("1. View Profile\n");
        printf("2. View Available Routes and Fees\n");
        printf("3. Register for Transport / Make Demo Payment\n");
        printf("4. View Payment History\n");
        printf("5. Logout\n");
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1:
                printf("\nStudent ID : %s\nName       : Demo Student\nDepartment : CSE\n", studentId);
                printf("Transport registration is semester-wise.\n");
                break;
            case 2:
                printRoutes();
                break;
            case 3:
                makePayment(studentId);
                break;
            case 4:
                studentPaymentHistory(studentId);
                break;
            case 5:
                printf("Logged out successfully.\n");
                break;
            default:
                printf("Invalid option.\n");
        }
        if (choice != 5) pauseScreen();
    } while (choice != 5);
}

static void viewDriverSchedules(const char *driverId) {
    FILE *fp = fopen(SCHEDULE_FILE, "rb");
    Schedule s;
    char today[20];
    int found = 0;
    currentDate(today, sizeof(today));
    printf("\n========== DRIVER DAILY DUTY NOTIFICATION ==========\n");
    printf("Date: %s | Driver ID: %s\n", today, driverId);
    if (!fp) {
        printf("No schedules have been created yet.\n");
        return;
    }
    while (fread(&s, sizeof(Schedule), 1, fp) == 1) {
        if (strcmp(s.driverId, driverId) == 0 &&
            (strcmp(s.date, today) == 0 || strcmp(s.date, "EVERYDAY") == 0)) {
            Route r;
            const char *routeName = getRouteById(s.routeId, &r) ? r.name : "Unknown route";
            printf("\n*** DUTY REMINDER ***\n");
            printf("Bus Number          : %s\n", s.busNumber);
            printf("Route               : %s\n", routeName);
            printf("Morning Pickup      : %s\n", s.pickupTime);
            printf("Campus Arrival      : %s\n", s.campusArrival);
            printf("Return Departure    : %s\n", s.returnDeparture);
            printf("Expected Return     : %s\n", s.expectedReturn);
            printf("Schedule Status     : %s\n", s.status);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No duty is scheduled for today. Contact the Transport Office if this seems incorrect.\n");
    printf("\nNote: This console reminder appears when the driver logs in. It is not a phone push notification.\n");
}

static void driverMenu(void) {
    char driverId[30], password[50];
    int choice;
    printf("\n========== DRIVER LOGIN ==========\n");
    readLine("Driver ID: ", driverId, sizeof(driverId));
    readLine("Password: ", password, sizeof(password));
    if (strcmp(driverId, "D1001") != 0 || strcmp(password, "pass123") != 0) {
        printf("Invalid driver credentials. Demo: D1001 / pass123\n");
        return;
    }
    do {
        printf("\n========== DRIVER PORTAL ==========\n");
        printf("1. View Today's Duty / Notifications\n");
        printf("2. View Assigned Schedule\n");
        printf("3. Logout\n");
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1:
            case 2:
                viewDriverSchedules(driverId);
                break;
            case 3:
                printf("Logged out successfully.\n");
                break;
            default:
                printf("Invalid option.\n");
        }
        if (choice != 3) pauseScreen();
    } while (choice != 3);
}

static void createSchedule(void) {
    Schedule s;
    FILE *fp;
    printf("\n========== CREATE DAILY SCHEDULE ==========\n");
    readLine("Date (YYYY-MM-DD) or EVERYDAY: ", s.date, sizeof(s.date));
    readLine("Driver ID (demo driver: D1001): ", s.driverId, sizeof(s.driverId));
    readLine("Bus number: ", s.busNumber, sizeof(s.busNumber));
    printRoutes();
    s.routeId = readInt("Route ID: ");
    if (!routeExists(s.routeId)) {
        printf("That route does not exist or is inactive.\n");
        return;
    }
    readLine("Morning pickup time (e.g., 07:00 AM): ", s.pickupTime, sizeof(s.pickupTime));
    readLine("Campus arrival time (e.g., 08:30 AM): ", s.campusArrival, sizeof(s.campusArrival));
    readLine("Return departure time (e.g., 04:00 PM): ", s.returnDeparture, sizeof(s.returnDeparture));
    readLine("Expected return time (e.g., 05:30 PM): ", s.expectedReturn, sizeof(s.expectedReturn));
    snprintf(s.status, sizeof(s.status), "SCHEDULED");

    fp = fopen(SCHEDULE_FILE, "ab");
    if (!fp) {
        printf("Error opening schedule file.\n");
        return;
    }
    if (fwrite(&s, sizeof(Schedule), 1, fp) == 1)
        printf("Schedule created successfully. Driver will see it after logging in on the relevant date.\n");
    else
        printf("Could not save schedule.\n");
    fclose(fp);
}

static void viewAllPayments(void) {
    FILE *fp = fopen(PAYMENT_FILE, "rb");
    Payment p;
    double total = 0.0;
    int count = 0;
    if (!fp) {
        printf("No payment records found.\n");
        return;
    }
    printf("\n================ ALL PAYMENT RECORDS ================\n");
    while (fread(&p, sizeof(Payment), 1, fp) == 1) {
        printf("Student: %s | Semester: %s | Route ID: %d | Amount: BDT %.2f | %s | %s\n",
               p.studentId, p.semester, p.routeId, p.amount, p.status, p.transactionId);
        if (strcmp(p.status, "SUCCESSFUL") == 0) {
            total += p.amount;
            count++;
        }
    }
    fclose(fp);
    printf("\nSuccessful transactions: %d\nTotal recorded amount: BDT %.2f\n", count, total);
}

static void adminMenu(void) {
    char username[30], password[50];
    int choice;
    printf("\n========== ADMIN LOGIN ==========\n");
    readLine("Username: ", username, sizeof(username));
    readLine("Password: ", password, sizeof(password));
    if (strcmp(username, "admin") != 0 || strcmp(password, "admin123") != 0) {
        printf("Invalid admin credentials. Demo: admin / admin123\n");
        return;
    }
    do {
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1. View Routes\n");
        printf("2. Add Route\n");
        printf("3. Create Daily Driver Schedule\n");
        printf("4. View All Payment Records\n");
        printf("5. Logout\n");
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: printRoutes(); break;
            case 2: addRoute(); break;
            case 3: createSchedule(); break;
            case 4: viewAllPayments(); break;
            case 5: printf("Logged out successfully.\n"); break;
            default: printf("Invalid option.\n");
        }
        if (choice != 5) pauseScreen();
    } while (choice != 5);
}

int main(void) {
    int choice;
    initializeRoutes();

    printf("====================================================\n");
    printf("   DIU STUDENT TRANSPORT MANAGEMENT SYSTEM\n");
    printf("====================================================\n");
    printf("Demo accounts:\n");
    printf("  Student: S1001 / pass123\n");
    printf("  Driver : D1001 / pass123\n");
    printf("  Admin  : admin / admin123\n");
    printf("\nNote: Route fees are examples. Payments are simulated.\n");

    do {
        printf("\n================ MAIN MENU ================\n");
        printf("1. Student Portal\n");
        printf("2. Driver Portal\n");
        printf("3. Admin Panel\n");
        printf("4. Exit\n");
        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1: studentMenu(); break;
            case 2: driverMenu(); break;
            case 3: adminMenu(); break;
            case 4: printf("Thank you for using DIU Student Transport Management System.\n"); break;
            default: printf("Invalid option. Please choose 1-4.\n");
        }
    } while (choice != 4);

    return 0;
}
