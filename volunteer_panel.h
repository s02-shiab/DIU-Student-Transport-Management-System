#ifndef DIU_VOLUNTEER_PANEL_H
#define DIU_VOLUNTEER_PANEL_H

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

#endif /* DIU_VOLUNTEER_PANEL_H */
