#ifndef DIU_ADMIN_CORE_H
#define DIU_ADMIN_CORE_H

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

#endif /* DIU_ADMIN_CORE_H */
