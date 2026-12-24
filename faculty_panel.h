#ifndef DIU_FACULTY_PANEL_H
#define DIU_FACULTY_PANEL_H

void registerFaculty(void) { Faculty f; FILE *fp;
    printf("\n--- Faculty Registration ---\n"); readWord("Faculty ID: ",f.id,MAX_ID);
    if(facultyExists(f.id)){ printf("Faculty ID already exists.\n"); pressEnter(); return; }
    readWord("Name: ",f.name,MAX_NAME);
    readWord("Department: ",f.department,MAX_DEPT);
    do { printf("Phone (11 digits): "); scanf("%14s",f.phone); clearInputBuffer(); } while(!isValidPhone(f.phone));
    readPassword("Password (min 4 characters): ",f.password);
    fp=fopen(FACULTY_FILE,"a");
    if(!fp){ printf("Cannot open %s\n",FACULTY_FILE); pressEnter(); return; }
    fprintf(fp,"%s %s %s %s %s\n",f.id,f.name,f.department,f.phone,f.password); fclose(fp);
    printf("Faculty registration successful.\n"); pressEnter(); }
void facultyLogin(void) {
    Faculty a[MAX_FACULTY]; int n=loadFaculty(a,MAX_FACULTY),i,found=0; char id[MAX_ID],pw[MAX_PASS];
    printf("\n--- Faculty Login ---\nFaculty ID: "); scanf("%14s",id); clearInputBuffer();
    printf("Password: "); scanf("%19s",pw); clearInputBuffer();
    for(i=0;i<n;i++) if(!strcmp(a[i].id,id)&&!strcmp(a[i].password,pw)){currentFaculty=a[i];found=1;break;}
    if(found){isFacultyLoggedIn=1;setActor("FACULTY %s",id);printf("Welcome, ");printName(currentFaculty.name);printf("!\n");}
    else printf("Invalid Faculty ID or password.\n"); pressEnter(); }
int loadFacultyBuses(FacultyBus a[],int max){
    FILE*f=fopen(FACULTY_BUS_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %d %39s %39s %9s",&a[n].busNo,&a[n].capacity,a[n].route,a[n].pickup,a[n].time)==5)n++;
    fclose(f);return n; } void viewFacultyBuses(void){
    FacultyBus a[MAX_FBUS];int n=loadFacultyBuses(a,MAX_FBUS),i;
    printf("\n--- Faculty Bus Routes & Schedules ---\n");
    if(!n) printf("No faculty bus has been configured yet.\n");
    for(i=0;i<n;i++) printf("Bus %d | Capacity %d | %s | Pickup: %s | Time: %s\n",a[i].busNo,a[i].capacity,a[i].route,a[i].pickup,a[i].time);
    pressEnter(); } int loadFacultyBookings(FacultyBooking a[],int max){
    FILE*f=fopen(FACULTY_BOOK_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %14s %d %d %d",&a[n].bookingId,a[n].facultyId,&a[n].busNo,&a[n].seatNo,&a[n].status)==5)n++;
    fclose(f);return n; } void bookFacultyBus(void){
    FacultyBus buses[MAX_FBUS];FacultyBooking books[MAX_FBOOK],b;int bn=loadFacultyBuses(buses,MAX_FBUS),n=loadFacultyBookings(books,MAX_FBOOK),i,j,seat,maxid=0,chosen=-1,count;
    FILE*f;
    if(!isFacultyLoggedIn){printf("Please login as faculty first.\n");pressEnter();return;}
    for(i=0;i<n;i++)if(books[i].status==1&&!strcmp(books[i].facultyId,currentFaculty.id)){printf("You already have an active faculty bus booking.\n");pressEnter();return;}
    viewFacultyBuses(); /* Displays list and returns after Enter. */
    if(!bn){return;}
    printf("Enter faculty bus number: "); scanf("%d",&b.busNo); clearInputBuffer();
    for(i=0;i<bn;i++)if(buses[i].busNo==b.busNo)chosen=i;
    if(chosen<0){printf("Bus not found.\n");pressEnter();return;}
    count=0;for(i=0;i<n;i++)if(books[i].status==1&&books[i].busNo==b.busNo)count++;
    if(count>=buses[chosen].capacity){printf("This bus is full.\n");pressEnter();return;}
    for(seat=1;seat<=buses[chosen].capacity;seat++){int taken=0;for(j=0;j<n;j++)if(books[j].status==1&&books[j].busNo==b.busNo&&books[j].seatNo==seat)taken=1;if(!taken)break;}
    if(seat>buses[chosen].capacity){printf("No seat available.\n");pressEnter();return;}
    for(i=0;i<n;i++)if(books[i].bookingId>maxid)maxid=books[i].bookingId;
    b.bookingId=maxid+1;b.seatNo=seat;b.status=1;strcpy(b.facultyId,currentFaculty.id);
    f=fopen(FACULTY_BOOK_FILE,"a");if(!f){printf("Could not save booking.\n");pressEnter();return;}
    fprintf(f,"%d %s %d %d %d\n",b.bookingId,b.facultyId,b.busNo,b.seatNo,b.status);fclose(f);
    printf("Faculty bus seat booked. Bus %d, Seat %d.\n",b.busNo,b.seatNo);pressEnter();
} void viewFacultyBooking(void){
    FacultyBooking a[MAX_FBOOK];int n=loadFacultyBookings(a,MAX_FBOOK),i,found=0;
    if(!isFacultyLoggedIn){printf("Please login first.\n");pressEnter();return;}
    printf("\n--- My Faculty Bus Bookings ---\n");
    for(i=0;i<n;i++)if(!strcmp(a[i].facultyId,currentFaculty.id)){printf("Booking %d | Bus %d | Seat %d | %s\n",a[i].bookingId,a[i].busNo,a[i].seatNo,a[i].status?"Active":"Cancelled");found=1;}
    if(!found) printf("No booking found.\n"); pressEnter(); }
void facultyPanel(void){
    int c;do{clearScreen();printf("\n========== FACULTY PANEL ==========\n");
        if(isFacultyLoggedIn){printf("Logged in as: ");printName(currentFaculty.name);printf(" (%s)\n",currentFaculty.id);}
        printf("1. Faculty Registration\n2. Faculty Login\n3. View Faculty Bus Routes/Schedules\n4. Reserve Faculty Bus Seat\n5. My Booking History\n6. Create Picnic / Special Trip\n7. Apply for Picnic Bus\n8. My Picnic Applications\n9. Logout / Back\nChoice: ");c=readInt();
        switch(c){case 1:registerFaculty();break;case 2:facultyLogin();break;case 3:viewFacultyBuses();break;case 4:bookFacultyBus();break;case 5:viewFacultyBooking();break;case 6:if(isFacultyLoggedIn)createPicnicTrip("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 7:if(isFacultyLoggedIn)requestPicnicReservation("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 8:if(isFacultyLoggedIn)myPicnicReservations("FACULTY",currentFaculty.id);else{printf("Please login first.\n");pressEnter();}break;case 9:isFacultyLoggedIn=0;setActor("GUEST");break;default:printf("Invalid choice.\n");pressEnter();}
    }while(c!=9); }
/* ================= PICNIC & SPECIAL TRIP RESERVATION ================= */
int loadPicnics(Picnic a[],int max){
    FILE *f=fopen(PICNIC_FILE,"r"); int n=0; char line[512]; if(!f) return 0;
    while(n<max && fgets(line,sizeof(line),f)){
        int got=sscanf(line,"%d %49s %39s %15s %9s %9s %d %d %11s %14s",
            &a[n].tripId,a[n].title,a[n].destination,a[n].date,a[n].depart,a[n].ret,
            &a[n].busNo,&a[n].capacity,a[n].createdByRole,a[n].createdById);
        if(got>=8){
            if(got<10){strcpy(a[n].createdByRole,"ADMIN");strcpy(a[n].createdById,"ADMIN");}
            n++; } } fclose(f); return n; }
int loadPicnicBookings(PicnicBooking a[],int max){
    FILE*f=fopen(PICNIC_BOOK_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %d %11s %14s %d",&a[n].bookingId,&a[n].tripId,a[n].role,a[n].userId,&a[n].status)==5)n++;
    fclose(f);return n; } void createPicnicTrip(const char *role,const char *userId){
    Picnic a[MAX_TRIPS],p; int n=loadPicnics(a,MAX_TRIPS),i,maxid=0; FILE *f;
    if(n>=MAX_TRIPS){printf("Trip list is full.\n");pressEnter();return;}
    for(i=0;i<n;i++) if(a[i].tripId>maxid) maxid=a[i].tripId; p.tripId=maxid+1;
    printf("\n--- Create Picnic / Special Trip ---\n");
    readWord("Trip title (use underscores): ",p.title,MAX_NAME);
    readWord("Destination: ",p.destination,MAX_PLACE);
    readWord("Date (YYYY-MM-DD): ",p.date,16);
    readTime("Departure time (HH:MM): ",p.depart);
    readTime("Return time (HH:MM): ",p.ret);
    p.busNo=readRange("Required / assigned bus number: ",1,9999);
    p.capacity=readRange("Expected seat capacity: ",1,60);
    strcpy(p.createdByRole,role); strncpy(p.createdById,userId,sizeof(p.createdById)-1); p.createdById[sizeof(p.createdById)-1]='\0';
    f=fopen(PICNIC_FILE,"a"); if(!f){printf("Could not save trip.\n");pressEnter();return;}
    fprintf(f,"%d %s %s %s %s %s %d %d %s %s\n",p.tripId,p.title,p.destination,p.date,p.depart,p.ret,p.busNo,p.capacity,p.createdByRole,p.createdById);
    fclose(f);
    printf("Trip proposal #%d created successfully by %s. Students can now apply; Admin will review applications.\n",p.tripId,role);
    pressEnter(); }

#endif /* DIU_FACULTY_PANEL_H */
