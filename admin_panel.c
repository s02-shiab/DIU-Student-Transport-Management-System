// Member 1
#include "admin_panel.h"
#include "admin_picnic.h"


float readFloat(const char *prompt, float min, float max) { float value; int ok; do {
        printf("%s", prompt); ok = scanf("%f", &value); clearInputBuffer();
        if (ok != 1 || value < min || value > max) {
            printf("Please enter a number between %.0f and %.0f.\n", min, max);
            ok = 0; } } while (!ok); return value; }

int saveBuses(Bus list[], int n) { int i;
    FILE *fp = fopen(BUS_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %d %d\n", list[i].busNumber, list[i].capacity, list[i].driverId);
    fclose(fp); return 1; }

int driverBusyElsewhere(Bus list[], int n, int driverId, int busNumber) { int i;
    for (i = 0; i < n; i++)
        if (list[i].driverId == driverId && list[i].busNumber != busNumber) return 1;
    return 0; }

void printBusTable(Bus list[], int n) { int i;
    printf("\n%-10s %-10s %-15s\n", "Bus No", "Capacity", "Driver ID");
    printf("----------------------------------\n"); for (i = 0; i < n; i++) {
        printf("%-10d %-10d ", list[i].busNumber, list[i].capacity);
        if (list[i].driverId == 0) printf("%-15s\n", "Not assigned"); else
            printf("%-15d\n", list[i].driverId); } }

void addBus(void) {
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

int saveRoutes(Route list[], int n) { int i;
    FILE *fp = fopen(ROUTE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %s %s %.2f\n", list[i].routeId, list[i].startPoint,
                list[i].destination, list[i].pickupLocation, list[i].semesterFee);
    fclose(fp); return 1; }

void addRoute(void) { Route list[MAX_ROUTES]; Route r; FILE *fp;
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

void updateRoute(void) {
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

int saveSchedules(Schedule list[], int n) { int i;
    FILE *fp = fopen(SCHEDULE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %d %d %d %s %s %s\n", list[i].scheduleId, list[i].busNumber,
                list[i].routeId, list[i].driverId, list[i].pickupTime,
                list[i].departureTime, list[i].returnTime); fclose(fp); return 1; }

int findScheduleById(Schedule list[], int n, int id) { int i; for (i = 0; i < n; i++)
        if (list[i].scheduleId == id) return i; return -1; }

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

void updateSchedule(void) { Schedule list[MAX_SCHEDULES];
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

void viewAllPayments(void) { Payment list[MAX_PAYMENTS];
    int n = loadPayments(list, MAX_PAYMENTS); int i; float total = 0;
    printf("\n--- All Payments ---\n"); if (n == 0)
        printf("\nNo payment has been made yet.\n"); else {
        printPaymentTable(list, n, 1); for (i = 0; i < n; i++)
            if (list[i].status == 1) total += list[i].amount;
        printf("\nTotal payments: %d    Total collected: %.2f BDT\n", n, total); }
    pressEnter(); }

void searchPayments(void) { Payment all[MAX_PAYMENTS];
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
    pressEnter(); }

void managePayments(void) { int choice; do { clearScreen();
        printf("\n========== MANAGE PAYMENTS ==========\n");
        printf("Current semester: %s\n\n", semesterShown(currentSemester));
        printf("1. View All Payments\n"); printf("2. Search by Student ID\n");
        printf("3. Set Current Semester\n"); printf("4. Back to Admin Panel\n");
        printf("\nEnter Your Choice: "); choice = readInt(); switch (choice) {
        case 1: viewAllPayments();    break; case 2: searchPayments();     break;
        case 3: setCurrentSemester(); break; case 4: break;
        default: printf("\nInvalid choice! Try again.\n"); pressEnter(); }
    } while (choice != 4); }

int driverExists(int driverId) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS);
    return findDriver(list, n, driverId) != -1; }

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
               list[i].phone, busStr, label); } }

void addDriver(void) {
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
    pressEnter(); }

void viewDrivers(void) { Driver list[MAX_DRIVERS];
    int n = loadDrivers(list, MAX_DRIVERS); printf("\n--- All Drivers ---\n");
    if (n == 0) printf("\nNo driver found. Please add a driver first.\n"); else {
        printDriverTable(list, n); printf("\nTotal drivers: %d\n", n); }
    pressEnter(); }

void updateDriver(void) { Driver list[MAX_DRIVERS];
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

int saveComplaints(Complaint list[], int n)
{ int i; FILE *fp = fopen(COMPLAINT_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%s|%s|%d|%s\n", list[i].complaintId, list[i].studentId,
                list[i].type, list[i].status, list[i].message); fclose(fp); return 1;
}

void deleteCommentsOf(int complaintId) { Comment list[MAX_COMMENTS];
    int n = loadComments(list, MAX_COMMENTS); int i;
    FILE *fp = fopen(COMMENT_FILE, "w"); if (fp == NULL) return;
    for (i = 0; i < n; i++) if (list[i].complaintId != complaintId)
            fprintf(fp, "%d|%d|%s|%s|%s\n", list[i].commentId, list[i].complaintId,
                    list[i].role, list[i].date, list[i].text); fclose(fp); }

void viewAllComplaints(void) {
    Complaint list[MAX_COMPLAINTS]; int n = loadComplaints(list, MAX_COMPLAINTS);
    int i, pending = 0; printf("\n--- All Complaints ---\n"); if (n == 0)
        printf("\nNo complaint has been submitted yet.\n"); else {
        printComplaints(list, n, 1); for (i = 0; i < n; i++) if (list[i].status == 0)
                pending++;
        printf("\nTotal: %d    Pending: %d    Resolved: %d\n", n, pending, n - pending);
    } pressEnter(); }

void resolveComplaint(void) { Complaint list[MAX_COMPLAINTS];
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
}

void addAdminComment(void) { Complaint list[MAX_COMPLAINTS];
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
    } while (choice != 6); }

void printDashboard(void) {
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
    pressEnter(); }

void searchStudent(void) { Student list[MAX_STUDENTS];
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
    } while (choice != 5); }

void printBookingTable(Booking list[], int n) {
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
    } pressEnter(); }

void viewBookingsByBus(void) { Booking all[MAX_BOOKINGS];
    Booking found[MAX_BOOKINGS]; int n = loadBookings(all, MAX_BOOKINGS);
    int i, count = 0, bus; printf("\n--- Bookings of a Bus ---\n");
    bus = readRange("Bus Number: ", 1, 9999); for (i = 0; i < n; i++)
        if (all[i].busNumber == bus) found[count++] = all[i]; if (count == 0)
        printf("\nNo booking found for Bus %d.\n", bus); else {
        printBookingTable(found, count);
        printf("\nActive bookings on Bus %d: %d\n", bus, countBooked(all, n, bus)); }
    pressEnter(); }

void adminCancelBooking(void) { Booking list[MAX_BOOKINGS];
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
    } while (choice != 4); }

void printBar(int percent) { char bar[11];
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
    pressEnter(); }

void bookingReport(void) { Booking bookings[MAX_BOOKINGS];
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
    pressEnter(); }

void pendingPaymentsList(void) { Payment pays[MAX_PAYMENTS];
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
    pressEnter(); }

void complaintReport(void) { Complaint list[MAX_COMPLAINTS];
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
    } while (choice != 4); }

void viewReports(void) { int choice; do { clearScreen();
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
    } while (choice != 8); }

int saveIssues(Issue list[], int n) { int i;
    FILE *fp = fopen(ISSUE_FILE, "w"); if (fp == NULL) return 0;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%d|%d|%s|%s|%d|%s\n", list[i].issueId, list[i].busNumber,
                list[i].volunteerId, list[i].date, list[i].type, list[i].status, list[i].text);
    fclose(fp); return 1; }

void printVolunteerTable(Volunteer list[], int n) { int i;
    char name[MAX_NAME], busStr[12];
    printf("\n%-4s %-22s %-13s %-6s\n", "ID", "Name", "Phone", "Bus");
    printf("------------------------------------------\n"); for (i = 0; i < n; i++) {
        spaced(list[i].name, name); if (list[i].busNumber == 0) strcpy(busStr, "-");
        else sprintf(busStr, "%d", list[i].busNumber);
        printf("%-4d %-22.22s %-13s %-6s\n", list[i].volunteerId, name, list[i].phone, busStr);
    } }

int readVolunteerBus(const char *prompt) { Bus buses[MAX_BUSES];
    int bn = loadBuses(buses, MAX_BUSES); int bus = readRange(prompt, 0, 9999);
    if (bus != 0 && findBus(buses, bn, bus) == -1) {
        printf("\nNo bus with this number. Add the bus first (Manage Buses).\n");
        return -1; } return bus; }

void addVolunteer(void) {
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
    pressEnter(); }

void viewVolunteers(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    printf("\n--- All Volunteers ---\n"); if (n == 0)
        printf("\nNo volunteer found. Please add a volunteer first.\n"); else {
        printVolunteerTable(list, n); printf("\nTotal volunteers: %d\n", n); }
    pressEnter(); }

void updateVolunteer(void) { Volunteer list[MAX_VOLUNTEERS];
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
    pressEnter(); }

void resolveProblemReport(void) { Issue list[MAX_ISSUES];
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
        showPassengers(bus); pressEnter(); }

void manageVolunteers(void) {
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
    } while (choice != 9); }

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

int adminLogin(void) { char username[30], password[30];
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
    } while (choice != 13); }
