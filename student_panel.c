// Member 3
#include "student_panel.h"
#include "admin_picnic.h"

Student currentStudent;
int isLoggedIn = 0;

int isValidStudentId(const char *id) {
    int i, len = (int)strlen(id); if (len < 10 || len > 12) return 0;
    for (i = 0; i < len; i++) { if (i == 3 || i == 6) { if (id[i] != '-') return 0; }
        else if (!isdigit((unsigned char)id[i])) return 0; } return 1; }

void chooseGender(char *dest) { int choice;
    printf("\nGender:\n"); printf("1. Male\n"); printf("2. Female\n");
    printf("3. Other\n"); choice = readRange("Choose (1-3): ", 1, 3);
    strcpy(dest, choice == 1 ? "Male" : choice == 2 ? "Female" : "Other"); }

int studentIdExists(const char *id) { Student s; char line[200];
    FILE *fp = fopen(STUDENT_FILE, "r"); if (fp == NULL) return 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseStudentLine(line, &s) && strcmp(s.studentId, id) == 0) { fclose(fp);
            return 1; } } fclose(fp); return 0; }

void registerStudent(void) {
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
    pressEnter(); }

void loginStudent(void) { char id[MAX_ID], pass[MAX_PASS];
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
    pressEnter(); }

int requireLogin(void) { if (!isLoggedIn) {
        printf("\nPlease login first (option 2).\n"); pressEnter(); return 0; }
    return 1; }

void viewProfile(void) { int i;
    printf("\n========== STUDENT PROFILE ==========\n\n");
    printf("Student ID : %s\n", currentStudent.studentId); printf("Name       : ");
    printName(currentStudent.name); printf("\n"); printf("Department : ");
    printName(currentStudent.department); printf("\n");
    printf("Gender     : %s\n", genderShown(currentStudent.gender));
    printf("Phone      : %s\n", currentStudent.phone); printf("Password   : ");
    for (i = 0; currentStudent.password[i] != '\0'; i++) putchar('*'); printf("\n");
    pressEnter(); }

int isSeatTaken(Booking list[], int n, int busNumber, int seat) { int i;
    for (i = 0; i < n; i++)
        if (list[i].status == 1 && list[i].busNumber == busNumber && list[i].seatNumber == seat)
            return 1; return 0; }

void printSeatMap(Booking list[], int n, int busNumber, int capacity) { int seat;
    printf("\nSeat map for Bus %d  (XX = already booked)\n\n", busNumber);
    for (seat = 1; seat <= capacity; seat++) {
        if (isSeatTaken(list, n, busNumber, seat)) printf("[XX] "); else
            printf("[%2d] ", seat); if (seat % 4 == 0) printf("\n"); }
    printf("\n\nAvailable seats: %d of %d\n", capacity - countBooked(list, n, busNumber), capacity);
}

void bookSeat(void) { Schedule sched[MAX_SCHEDULES]; Bus buses[MAX_BUSES];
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

void cancelBooking(void) {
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
}

void semesterPayment(void) { Booking bookings[MAX_BOOKINGS];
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

void forgotPassword(void) { Student list[MAX_STUDENTS];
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

int countAdminComments(Comment list[], int n, int complaintId) { int i, count = 0;
    for (i = 0; i < n; i++)
        if (list[i].complaintId == complaintId && strcmp(list[i].role, "ADMIN") == 0)
            count++; return count; }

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
    pressEnter(); }

void viewMyComplaints(void) { Complaint all[MAX_COMPLAINTS];
    Complaint mine[MAX_COMPLAINTS]; int n = loadComplaints(all, MAX_COMPLAINTS);
    int i, count = 0; printf("\n--- My Complaints ---\n"); for (i = 0; i < n; i++)
        if (strcmp(all[i].studentId, currentStudent.studentId) == 0)
            mine[count++] = all[i]; if (count == 0)
        printf("\nYou have not submitted any complaint.\n"); else {
        printComplaints(mine, count, 0); printf("\nTotal complaints: %d\n", count); }
    pressEnter(); }

void replyToComplaint(void) { Complaint all[MAX_COMPLAINTS];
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
    } while (choice != 4); }

int saveCurrentStudent(void) {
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
            } } return count; }

int countNotifications(void) {
    char notes[MAX_NOTES][MSG_LEN]; return buildNotifications(notes); }

void viewNotifications(void) { char notes[MAX_NOTES][MSG_LEN];
    int n = buildNotifications(notes); int i;
    printf("\n========== NOTIFICATIONS ==========\n\n"); if (n == 0)
        printf("No notifications.\n"); for (i = 0; i < n; i++)
        printf("%2d. %s\n", i + 1, notes[i]); pressEnter(); }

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
    pressEnter(); }

void studentPanel(void) { int choice; do { clearScreen();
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
    } while (choice != 18); }
