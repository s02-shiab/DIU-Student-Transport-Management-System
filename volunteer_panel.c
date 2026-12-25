// Member 2
#include "volunteer_panel.h"

Volunteer currentVolunteer;
int isVolunteerLoggedIn = 0;

int markBoarded(int bus, const char *studentId) { FILE *fp;
    char today[12], tm[8]; time_t now; if (boardedToday(bus, studentId, NULL))
        return 0; fp = fopen(ATTENDANCE_FILE, "a"); if (fp == NULL) return 0;
    now = time(NULL); todayString(today);
    strftime(tm, sizeof(tm), "%H:%M", localtime(&now));
    fprintf(fp, "%s %s %d %s\n", today, tm, bus, studentId); fclose(fp); return 1; }

int volunteerBusNow(void) { Volunteer list[MAX_VOLUNTEERS]; Bus buses[MAX_BUSES];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int bn = loadBuses(buses, MAX_BUSES);
    int pos = findVolunteer(list, n, currentVolunteer.volunteerId); if (pos == -1)
        return 0; currentVolunteer.busNumber = list[pos].busNumber;
    if (findBus(buses, bn, currentVolunteer.busNumber) == -1) return 0;
    return currentVolunteer.busNumber; }

void loginVolunteer(void) {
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
    pressEnter(); }

int requireVolunteerLogin(void) { if (!isVolunteerLoggedIn) {
        printf("\nPlease login first (option 1).\n"); pressEnter(); return 0; }
    return 1; }

void forgotVolunteerPassword(void) { Volunteer list[MAX_VOLUNTEERS];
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
    pressEnter(); }

int saveCurrentVolunteer(void) { Volunteer list[MAX_VOLUNTEERS];
    int n = loadVolunteers(list, MAX_VOLUNTEERS);
    int pos = findVolunteer(list, n, currentVolunteer.volunteerId); if (pos == -1)
        return 0; strcpy(list[pos].phone, currentVolunteer.phone);
    strcpy(list[pos].password, currentVolunteer.password);
    return saveVolunteers(list, n); }

void viewVolunteerProfile(void) {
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
    } while (choice != 4); }

void volunteerPassengerList(void) {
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
    } while (1); pressEnter(); }

void reportProblem(void) { Issue list[MAX_ISSUES];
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
    pressEnter(); }

void viewMyProblemReports(void) { Issue all[MAX_ISSUES];
    Issue mine[MAX_ISSUES]; int n = loadIssues(all, MAX_ISSUES); int i, count = 0;
    printf("\n--- My Problem Reports ---\n"); for (i = 0; i < n; i++)
        if (all[i].volunteerId == currentVolunteer.volunteerId)
            mine[count++] = all[i]; if (count == 0)
        printf("\nYou have not reported any problem.\n"); else {
        printIssues(mine, count); printf("\nTotal reports: %d\n", count); }
    pressEnter(); }

void volunteerPanel(void) { int choice; do { clearScreen();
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
