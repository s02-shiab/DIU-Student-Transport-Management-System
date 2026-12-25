// Member 1
#include "admin_picnic.h"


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
    fclose(f);return n; }

void createPicnicTrip(const char *role,const char *userId){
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
}

void myPicnicReservations(const char *role,const char *userId){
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

void picnicManagementMenu(void){
    int c;do{printf("\n--- Picnic & Special Trip Management ---\n1. Create Trip\n2. View Trips\n3. View/Approve/Deny Picnic Bus Applications\n4. Back\nChoice: ");c=readInt();
        switch(c){case 1:adminCreatePicnic();break;case 2:viewPicnicTrips();break;case 3:managePicnicReservations();break;case 4:break;default:printf("Invalid choice.\n");pressEnter();}
    }while(c!=4); }
