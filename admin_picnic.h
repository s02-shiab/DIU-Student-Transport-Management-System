#ifndef DIU_ADMIN_PICNIC_H
#define DIU_ADMIN_PICNIC_H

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

#endif /* DIU_ADMIN_PICNIC_H */
