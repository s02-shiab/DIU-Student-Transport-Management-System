#ifndef DIU_STUDENT_PANEL_H
#define DIU_STUDENT_PANEL_H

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

#endif /* DIU_STUDENT_PANEL_H */
