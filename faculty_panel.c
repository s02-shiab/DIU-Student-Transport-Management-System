// Member 1
#include "faculty_panel.h"
#include "admin_picnic.h"

Faculty currentFaculty;
int isFacultyLoggedIn = 0;

int loadFaculty(Faculty a[], int max) {
    FILE *f=fopen(FACULTY_FILE,"r"); int n=0; if(!f) return 0;
    while(n<max && fscanf(f,"%14s %49s %29s %14s %19s",a[n].id,a[n].name,a[n].department,a[n].phone,a[n].password)==5) n++;
    fclose(f); return n; }

int facultyExists(const char *id) {
    Faculty a[MAX_FACULTY]; int n=loadFaculty(a,MAX_FACULTY),i;
    for(i=0;i<n;i++) if(!strcmp(a[i].id,id)) return 1; return 0; }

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

void viewFacultyBuses(void){
    FacultyBus a[MAX_FBUS];int n=loadFacultyBuses(a,MAX_FBUS),i;
    printf("\n--- Faculty Bus Routes & Schedules ---\n");
    if(!n) printf("No faculty bus has been configured yet.\n");
    for(i=0;i<n;i++) printf("Bus %d | Capacity %d | %s | Pickup: %s | Time: %s\n",a[i].busNo,a[i].capacity,a[i].route,a[i].pickup,a[i].time);
    pressEnter(); }

int loadFacultyBookings(FacultyBooking a[],int max){
    FILE*f=fopen(FACULTY_BOOK_FILE,"r");int n=0;if(!f)return 0;
    while(n<max&&fscanf(f,"%d %14s %d %d %d",&a[n].bookingId,a[n].facultyId,&a[n].busNo,&a[n].seatNo,&a[n].status)==5)n++;
    fclose(f);return n; }

void bookFacultyBus(void){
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
}

void viewFacultyBooking(void){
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
