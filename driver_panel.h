#ifndef DIU_DRIVER_PANEL_H
#define DIU_DRIVER_PANEL_H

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

#endif /* DIU_DRIVER_PANEL_H */
