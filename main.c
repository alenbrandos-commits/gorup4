#include<stdio.h>
#include<windows.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>

int a=0,b=0;
int an,pi;
float bal;
char pins[50];
char na[50];
// account structure
struct User {
    char username[50];
    int ac_num; 
    int pin;
    float balance;
    int req;
};
//creat admin account
void adminac() {
    FILE *fp = fopen("users.dat", "rb");
    struct User u;
    int found = 0;

    if (fp != NULL) {
        while (fread(&u, sizeof(struct User), 1, fp)) {
            if (u.ac_num == 1234) {
                found = 1;
                break;
            }
        }
        fclose(fp);
    }

    // If admin not found, create it
    if (!found) {
        fp = fopen("users.dat", "ab");
        if (!fp) {
            printf("Error opening file!\n");
            return;
        }

        struct User admin;
        memset(&admin, 0, sizeof(admin));

        strcpy(admin.username, "Admin");
        admin.ac_num = 1234;
        admin.pin = 1234;
        admin.balance = 999999;
        admin.req=0;

        fwrite(&admin, sizeof(struct User), 1, fp);
        fclose(fp);
    }
}
//generate random account numver
int generate_acc_num() {
    return rand() % 9000 + 1000;
}
void enableANSI() { 
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
void re(){
    enableANSI();

      printf("\033[17A");
      printf("\r");
}
void printFrame(char *f[], int n){
    system("cls");
    for(int i = 0; i < n; i++){
        printf("%s\n", f[i]);
    }
}
void ani(){
    //-------------------------------------------------------------------------
    if(a==0&&b==0){ //entri animation 
    
 char *f1[] = {
"+----------------------------------------------",
"|        ",
"|         ",
"|           ",
"|          ",
"|           ",
"|   ",
"|   ",
"|    ",
"|   ",
"|   ",
"|            ",
"|            ",
"|           ",
"|          ",
"|      ",
"|                                     BANK KASH",
"+----------------------------------------------"
};


int n = 18;

        printFrame(f1, n); Sleep(300);
    
    a=1;
    }
else if((a==3)&&(b==1 || b==0 || b==2)){ // creat accout animation
     printf("\033[16A");
      printf("\r");
    for(int i = 0; i <16; i++) {
        
            if(i==7){
                if(b==0) printf("        ENTER YOUR NAME:                             ");
                else if(b==1 || b==2) {
                    printf("        ENTER YOUR NAME: %s                              ", na);
                }
                }
            else if(i==3) printf("          o---CREATING ACCOUNT---o                      ");
            else if(i==9) 
                         {if(b==0 || b==1) printf("        MAKE A PIN:                     ");
                         else if(b==2) printf("        MAKE A PIN: %s              ", pins);
                        }
            else if(i==15)printf("                                                    \r ENTER...");
            else printf("                                                     ");
        if (i!=15)printf("\n");
        Sleep(50);
    }  }
    //-------------------------------------------------------------------------------
    else if(a==3 && b==3){ /// creat susses fiull and give acount num
        printf("\033[12A");
      printf("\r");
        printf("|                                  \n"); Sleep(100);
        printf("|   ACCOUNT CREATED SUCESSFULLY    \n"); Sleep(100);
        printf("|                                  \n"); Sleep(100);
        printf("|          WELCOME %s             \n",na); Sleep(100);
        printf("|             IN                                        \n"); Sleep(100);
        printf("|                                                     \n"); Sleep(100);
        printf("|           BANK CASH                                  \n"); Sleep(100);
        printf("|                                  \n"); Sleep(100);
        printf("| YOUR ACCOUNT NUMBER IS  %d      \n",an); Sleep(100);
        printf("|                                  \n"); Sleep(100);
        printf("|                                  \n"); Sleep(100);
        printf("|                                  \n"); Sleep(100);
        printf("|                                  \n|                         \n                 \n\n"); Sleep(3000);
       Sleep(400);
    }
    //-----------------------------------------------------------------------------------
    else if((a==2)&&(b==1 || b==0 || b==2)){ // creat accout animation
      enableANSI();

      printf("\033[16A");
      printf("\r");

    for(int i = 0; i <16; i++) {
        
            if(i==7){
                if(b==0) printf("     ENTER YOUR ACCOUNT NUMBER:                               ");
                else if(b==1 || b==2) {
                    printf("     ENTER YOUR ACCOUNT NUMBER: %d                             ", an);
                }
                }
            else if(i==3) printf("             o---login ACCOUNT---o                      ");
            else if(i==9) 
                         {if(b==0 || b==1) printf("     ENTER YOUR PIN:                                 ");
                            else if(b==2) printf("     ENTER YOUR PIN: %s                          ", pins);           
                        }
            else if(i==15)printf("                                                         \r ENTER...");
            else printf("                                                               ");
        if (i!=15)printf("\n");          
        Sleep(50);
    }  }


    }
void create_account() { //when a==3; and b==0 
    FILE *fp = fopen("users.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    struct User u;
    memset(&u, 0, sizeof(u));

    ani(); //when a=3;b=0;
    scanf("%s", u.username);
    strcpy(na, u.username);
    b=1;
    ani(); // when a=3;b=1;
    scanf("%d", &u.pin);
    b=2;
    pi=u.pin;
     int c=0;
     while (pi != 0) {
        pi = pi / 10;
        c++;}
        memset(pins, 0, sizeof(pins));
        for(int i=0; i<c; i++ ){
            pins[i]='*';
        }
    ani();
    printf("\r            ");
    printf("\033[2A");
    printf("\r               Creating New Account");
    for (int i = 0; i < 20; i++) {
        printf(". ");
        fflush(stdout);
        Sleep(120);
        if ((i + 1) % 4 == 0) {
            Sleep(180);
            printf("\b \b\b \b\b \b\b \b\b \b\b \b\b \b\b \b");
            fflush(stdout);
        }
    }
    u.ac_num = generate_acc_num();
    an=u.ac_num;
    u.balance = 0.0f;
    u.req=0;
    b=3;
    Sleep(200);
    ani();//done animation when a=3 and b=3;

    fwrite(&u, sizeof(struct User), 1, fp);
    fclose(fp);
     a=1;
     b=0;

}
void logcre_ui(){ // when a=1;
    re();
    for(int i = 0; i <16; i++) {
            if(i==8) printf("        1.LOG IN / 2.CREATE ACCOUNT                     ");
            else if(i==15) printf("                             \r ENTER...");
            else printf("                                                                                         "); 
        
        if (i!=15)printf("\n");                
        Sleep(70);
        }
        printf("\n\n             BANK CASH");
        printf("\033[2A");
        printf("\r ENTER...");
     while(1){
    scanf("%d",& a); 
    if(a==1||a==2){
        a=a+1;
        break;
    }else{
         printf("\033[3A");
         printf("                   ENTER...1/2         ");
         Sleep(2300);
         printf("\r                                       \n\n                       ");

        printf("\r ENTER...");
        
    }
    
}
  }
void login(){
    FILE *fp;
    struct User u;
    int found = 0;
    ani();
    scanf("%d", &an);
    
    b=1;
    ani();
    scanf("%d", &pi);
    b=2;
    int tempi;
    tempi=pi;
     int c=0;
     while (pi != 0) {
        pi = pi / 10;
        c++;}
        memset(pins, 0, sizeof(pins));
        for(int i=0; i<c; i++ ){
            pins[i]='*';
        }
    pi=tempi;
    ani();
    printf("\r            ");
    printf("\033[2A");
    printf("\r               log in your Account");
    for (int i = 0; i < 8; i++) {
        printf(". ");
        fflush(stdout);
        Sleep(120);
        if ((i + 1) % 4 == 0) {
            Sleep(180);
            printf("\b \b\b \b\b \b\b \b\b \b\b \b\b \b\b \b");
            fflush(stdout);
        }
    }

    fp = fopen("users.dat", "rb");
    if (!fp) {
        printf("No accounts found!\n");
        b=0;
        return;
    }
    if(an==1234 && pi==1234) b=144;

    while (fread(&u, sizeof(struct User), 1, fp)) {
        if (u.ac_num == an && u.pin == pi) {
            found = 1;
            strcpy(na,u.username);
            bal=u.balance;
            a=4;
            break;
        }
    }

    fclose(fp);

    if (!found) {
        printf("\033[1A");
        printf("\n               Wrong Account or PIN!\n\n\n");
        Sleep(1000);
    }
    b=0;
}
void ui(){
    
     FILE *fp;
    struct User u;
     fp = fopen("users.dat", "rb");
    while (fread(&u, sizeof(struct User), 1, fp)) {
        if (u.ac_num == an && u.pin == pi){
            bal=u.balance;
            break;
        }
    }
    fclose(fp);
     enableANSI();

      printf("\033[13A");
      printf("\r");
    if(an==1234 && pi==1234){
        for(int i = 1; i <17; i++) {
        
            if(i==1) printf(" PROFILE: %s    ACCOUNT NUMBER-%d    ",na,an);    
            else if(i==2) printf(" BALANCE- %.2f                              ",bal);
            else if(i==3) printf("-----------------------------------------------");
            else if(i==6)           printf("     1. view accounts  2. delet account                    ");
            else if(i==8) printf("     3. money request  4. logout               ");           
            else if(i==12) printf("for refresh enter 888                       ");            
            else if(i==16)printf("                                                      \r ENTER...");
            else printf("                                                                                          ");
        if (i!=16)printf("\n"); 
        Sleep(50);
    }  
      scanf("%d", & a);
      if((a<888 && a>4)  || a<1) {
         printf("\033[3A");
         printf("\r ENTER 1/2/3/4                             ");
         Sleep(2000);
         a=4;
         return;
      }
      a=a+8;
            
        }
    else{
        for(int i = 1; i <17; i++) {
        
            if(i==1) printf(" PROFILE: %s    ACCOUNT NUMBER-%d    ",na,an);    
            else if(i==2) printf(" BALANCE- %.2f                              ",bal);
            else if(i==3) printf("-----------------------------------------------");
            else if(i==6) printf("     1. add money       2.send money          ");
            else if(i==8) printf("     3.cashout          4.logout             ");           
            else if(i==14) printf("for refresh enter 888                       ");            
            else if(i==16)printf("                                                        \r ENTER...");
            else printf("                                                                                                  ");
        if (i!=16)printf("\n");     
        Sleep(50);
    }  
      scanf("%d", & a);
       if((a<888 && a>4)  || a<1) {
         printf("\033[3A");
         printf("\r ENTER 1/2/3/4                             ");
         Sleep(2000);
         a=4;
         return;
      }
      a=a+4;
    }
        
    
}
void send_money() {
    FILE *fp, *temp;
fp = fopen("users.dat", "rb");
struct User u;
int found = 0;

if (fp != NULL) {
    while (fread(&u, sizeof(struct User), 1, fp)) {
        if (u.ac_num == an) {
            found = 1;
            break;
        }
    }
    if(!found){ 
        enableANSI();
        printf("\033[12A");
        printf("\r");
        for (int i=1; i<10;i++){
            if(i==5) printf("          ACCOUNT HAS BEEN               ");
            else if(i==6) printf("          deleted buy Admin              ");
            else printf("                                         ");
            printf("\n");
        }
        fclose(fp);
        Sleep(5000);
        a=0;
        b=0;
        return;
    }
    fclose(fp);
}

struct User sender, receiver;
int receiver_ac, sender_ac, pin;
float amount;
int sender_found = 0, receiver_found = 0;

printf("\033[13A");
printf("\r");

for(int i = 1; i <14; i++) {  
    if(i==7) printf("       Enter Receiver Account Number:                    ");
    else if(i==13) printf("                           \rENTER...");
    else printf("                                                  ");
    if (i!=13) printf("\n");
    Sleep(50);
}  

scanf("%d", &receiver_ac);

printf("\033[13A");
printf("\r");

for(int i = 1; i <14; i++) {  
    if(i==7) printf("       Enter Amount to Send:                      ");
    else if(i==13) printf("                           \rENTER...");
    else printf("                                                  ");
    if (i!=13) printf("\n");
    Sleep(50);
}  

scanf("%f", &amount);  

if (amount >= bal) {
    printf("\033[3A");
    printf("\r");
    printf("Invalid amount!  ");
    Sleep(3000);
    a=4;
    return;
}

fp = fopen("users.dat", "rb");
if (!fp) {
    printf("No database found!\n");
    return;
}

// find sender + receiver first
while (fread(&u, sizeof(struct User), 1, fp)) {
    if (u.ac_num == an) {
        sender = u;
        sender_found = 1;
    }
    if (u.ac_num == receiver_ac) {
        receiver = u;
        receiver_found = 1;
    }
}

fclose(fp);

if (!receiver_found) {
    printf("\033[3A");
    printf("\r");
    printf("Receiver account not found!");
    Sleep(3000);
    a=4;
    return;
}

// update balances
sender.balance -= amount;
bal = bal - amount;
receiver.balance += amount;

// rewrite file
fp = fopen("users.dat", "rb");
temp = fopen("temp.dat", "wb");

while (fread(&u, sizeof(struct User), 1, fp)) {

    if (u.ac_num == sender.ac_num) {

        fwrite(&sender, sizeof(struct User), 1, temp);
    }
    else if (u.ac_num == receiver.ac_num) {
        fwrite(&receiver, sizeof(struct User), 1, temp);
    }
    else {
        fwrite(&u, sizeof(struct User), 1, temp);
    }
}

fclose(fp);
fclose(temp);

remove("users.dat");
rename("temp.dat", "users.dat");

printf("\033[4A");
    printf("\r");

printf("Money sent successfully!               \n");
printf("Sent %.2f to account %d   ", amount, receiver_ac);
Sleep(4000);

a=4;
b=0;
return;
}
void cashout (){
    FILE *fp, *temp;
fp = fopen("users.dat", "rb");
struct User u;
int found = 0;

if (fp != NULL) {
    while (fread(&u, sizeof(struct User), 1, fp)) {
        if (u.ac_num == an) {
            found = 1;
            break;
        }
    }
    if(!found){ 
        enableANSI();
        printf("\033[12A");
        printf("\r");
        for (int i=1; i<10;i++){
            if(i==5) printf("          ACCOUNT HAS BEEN               ");
            else if(i==6) printf("          deleted buy Admin              ");
            else printf("                                         ");
            printf("\n");
        }
        fclose(fp);
        Sleep(5000);
        a=0;
        b=0;
        return;
    }
    fclose(fp);
}

struct User sender, receiver;
int receiver_ac, sender_ac, pin;
float amount;
int sender_found = 0, receiver_found = 0;

receiver_ac=1234;

printf("\033[13A");
printf("\r");

for(int i = 1; i <14; i++) {  
    if(i==7) printf("       Enter Amount to Send:                      ");
    else if(i==13) printf("                           \rENTER...");
    else printf("                                                  ");
    if (i!=13) printf("\n");
    Sleep(50);
}  

scanf("%f", &amount);  

if (amount >= bal) {
    printf("\033[3A");
    printf("\r");
    printf("Invalid amount!  ");
    Sleep(3000);
    a=4;
    return;
}

fp = fopen("users.dat", "rb");
if (!fp) {
    printf("No database found!\n");
    return;
}

// find sender + receiver first
while (fread(&u, sizeof(struct User), 1, fp)) {
    if (u.ac_num == an) {
        sender = u;
        sender_found = 1;
    }
    if (u.ac_num == receiver_ac) {
        receiver = u;
        receiver_found = 1;
    }
}

fclose(fp);

if (!receiver_found) {
    printf("\033[3A");
    printf("\r");
    printf("Receiver account not found!");
    Sleep(3000);
    a=4;
    return;
}

// update balances
sender.balance -= amount;
bal = bal - amount;
receiver.balance += amount;

// rewrite file
fp = fopen("users.dat", "rb");
temp = fopen("temp.dat", "wb");

while (fread(&u, sizeof(struct User), 1, fp)) {

    if (u.ac_num == sender.ac_num) {

        fwrite(&sender, sizeof(struct User), 1, temp);
    }
    else if (u.ac_num == receiver.ac_num) {
        fwrite(&receiver, sizeof(struct User), 1, temp);
    }
    else {
        fwrite(&u, sizeof(struct User), 1, temp);
    }
}

fclose(fp);
fclose(temp);

remove("users.dat");
rename("temp.dat", "users.dat");

printf("\033[4A");
    printf("\r");

printf("cast successfully!               \n");
printf("Sent %.2f to account %d   ", amount, receiver_ac);
Sleep(4000);

a=4;
b=0;
return;

}
void add() {
    FILE *fp;
    struct User u;

    // 🔥 STEP 1: check account exists
    fp = fopen("users.dat", "rb");

    if (!fp) {
        printf("No database found!\n");
        return;
    }

    int found = 0;

    while (fread(&u, sizeof(struct User), 1, fp)) {
        if (u.ac_num == an) {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found) {
        enableANSI();
        printf("\033[12A");
        printf("\r");

        for (int i = 1; i < 10; i++) {
            if (i == 5)
                printf("          ACCOUNT HAS BEEN               ");
            else if (i == 6)
                printf("          deleted by Admin              ");
            else
                printf("                                         ");
            printf("\n");
        }

        Sleep(5000);
        a = 0;
        b = 0;
        return;
    }

    // 🔥 STEP 2: take input
    int amount;

    printf("\033[13A");
    printf("\r");

    for(int i = 1; i <14; i++) {  
        
        if(i==7)printf("             Enter amount...                    ");
        else if(i==13)printf("                           \rENTER...");
        else printf("                                                  ");
        if (i!=13)printf("\n");
        Sleep(50);
    }  
    scanf("%d", &amount);

    // 🔥 STEP 3: update file safely
    fp = fopen("users.dat", "rb+");   // IMPORTANT FIX

    if (!fp) {
        printf("No database found!\n");
        return;
    }

    found = 0;

    while (fread(&u, sizeof(struct User), 1, fp)) {

        if (u.ac_num == an) {

            u.req = amount;

            // go back to overwrite correct record
            fseek(fp, -(long)sizeof(struct User), SEEK_CUR);

            fwrite(&u, sizeof(struct User), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    printf("\033[3A");
    printf("\r");

    if (found)
        printf("Money request successfully!");
    else
        printf("Failed to update request!");
    
    
        Sleep(1500);
    a = 4;
    b = 0;
    return;
}
void addre() {
    enableANSI();
    FILE *fp;
    struct User u;
    int b=0;
    fp = fopen("users.dat", "rb+");
    while (fread(&u, sizeof(struct User), 1, fp)) {

        if (u.req > 0) {
            b++;
            
        } }
         fclose(fp);

    fp = fopen("users.dat", "rb+");

    if (!fp) {
        printf("No database found!\n");
        return;
    }

    int found = 0; 
    if(b>0){
        printf("\033[12A");
            printf("\r");
       printf("         --- Pending Requests ---         \n");

    }

    while (fread(&u, sizeof(struct User), 1, fp)) {

        if (u.req > 0) {
            printf("Account No: %d | Request: %d                   \n", u.ac_num, u.req);
            found = 1;
        }
    }if(found==1){
        for(int i=1;i<10-b;i++){
            printf("                                                                                    \n");
        }
        printf("                                        \rEnter 1 for back\n");
        printf("                                        \rEnter...");
         
    }

    if (!found) {
        printf("\033[12A");
      printf("\r");
    for(int i=1;i<12;i++){
        if(i==4) printf("             No pending requests found!      \n");
        else printf("                                              \n");
        }
        printf("                                   \r ENTER...");
        fclose(fp);
        Sleep(5000);
        a=4;
        printf("\033[2A");
        printf("\r");
        return;
    }

    int acc;
    printf("                                                               \rEnter Account Number to approve: ");
    scanf("%d", &acc);

    rewind(fp); 
   
   int amount;
   int d=0;
    while (fread(&u, sizeof(struct User), 1, fp)) {

        if (u.ac_num == acc && u.req > 0) {

            u.balance += u.req;
            amount=u.req;
            u.req = 0;

            fseek(fp, -(long)sizeof(struct User), SEEK_CUR);
            fwrite(&u, sizeof(struct User), 1, fp);
             printf("\033[3A");
            printf("                 \r              Request approved!");
            Sleep(3000);
            d=1;

            break;
        }
    }
     if(d==0){
        printf("\033[3A");
        printf("                    \r  no Account number match!");
       Sleep(3000);

    }
    rewind(fp); 
     while (fread(&u, sizeof(struct User), 1, fp)) {

        if (u.ac_num == 1234) {

            u.balance -= amount;

            fseek(fp, -(long)sizeof(struct User), SEEK_CUR);
            fwrite(&u, sizeof(struct User), 1, fp);

        
            break;
        }
    }

    fclose(fp); 
    a=4;
    return;
}
void show(){
enableANSI();
FILE *fp;
struct User u;
int b=0;

fp = fopen("users.dat", "rb+");
while (fread(&u, sizeof(struct User), 1, fp)) {
    if (u.ac_num != 1234) {
        b++;
    }
}
fclose(fp);

fp = fopen("users.dat", "rb+");

if (!fp) {
    printf("No database found!\n");
    return;
}

int found = 0; 
if(b>0){
    printf("\033[12A");
    printf("\r");
    printf("         --- All Accounts ---         \n");
}

while (fread(&u, sizeof(struct User), 1, fp)) {

    if (u.ac_num != 1234) {
        printf("Acc: %d | Name: %s | Balance: %.2f               \n", u.ac_num, u.username, u.balance);
        found = 1;
    }
}

if(found==1){
    for(int i=1;i<10-b;i++){
        printf("                                                                                         \n");
    }
    printf("                                        \rEnter 1 for back\n");
    printf("                                        \rEnter...");
}

if (found == 1){char v;
scanf(" %c", &v);
printf("\033[3A");}

if (!found) {
    printf("\033[12A");
    printf("\r");
    for(int i=1;i<12;i++){
        if(i==4) printf("             No accounts found!      \n");
        else printf("                                              \n");
    }
    printf("                                   \r ENTER...");
    fclose(fp);
    a=4;
    Sleep(3000);
    printf("\033[2A");
    printf("\r");
    return;
}

fclose(fp);

a=4;
return;}
void delet() {
    enableANSI();
FILE *fp, *temp;
struct User u;
int b=0;

fp = fopen("users.dat", "rb+");
while (fread(&u, sizeof(struct User), 1, fp)) {
    if (u.ac_num != 1234) {
        b++;
    }
}
fclose(fp);

fp = fopen("users.dat", "rb+");

if (!fp) {
    printf("No database found!\n");
    return;
}

int found = 0; 
if(b>0){
    printf("\033[12A");
    printf("\r");
    printf("         --- All Accounts ---         \n");
}

while (fread(&u, sizeof(struct User), 1, fp)) {

    if (u.ac_num != 1234) {
        printf("Account No: %d                                     \n", u.ac_num);
        found = 1;
    }
}

if(found==1){
    for(int i=1;i<10-b;i++){
        printf("                                                                             \n");
    }
    printf("                                        \rEnter 1 for back\n");
    printf("                                            \rEnter...");
}

if (!found) {
    printf("\033[12A");
    printf("\r");
    for(int i=1;i<12;i++){
        if(i==4) printf("             No accounts found!      \n");
        else printf("                                              \n");
    }
    printf("                                   \r ENTER...");
    fclose(fp);
    Sleep(5000);
    a=4;
    printf("\033[2A");
    printf("\r");
    return;
}

int acc;
printf("                                                               \rEnter Account Number to delete: ");
scanf("%d", &acc);

fclose(fp);


fp = fopen("users.dat", "rb");
temp = fopen("temp.dat", "wb");
int d=0;

while (fread(&u, sizeof(struct User), 1, fp)) {

    if (u.ac_num == acc && u.ac_num != 1234) {
        printf("\033[3A");
        printf("                 \r              Account Deleted!");
        Sleep(3000);
        d=1;
        continue; 
    }
    

    fwrite(&u, sizeof(struct User), 1, temp);
}

fclose(fp);
fclose(temp);
if(d==0){
        printf("\033[3A");
        printf("                    \r  no Account number match!");
       Sleep(3000);

    }

remove("users.dat");
rename("temp.dat", "users.dat");

a=4;
return;
}

void ref(){
    a=4;
    
      printf("\033[3A");
      printf("\r");
      return ;
}
void logout(){
    re();
    for(int i=1; i<17;i++){
        printf("                                 \n");
}
a=0;
b=0;
}
int main(){
    srand(time(0));
    if(a==0) adminac();
    while(1){
        if(a==0) ani();
        else if(a==1) logcre_ui();
        else if(a==2) login();
        else if(a==3) create_account();
        else if(a==4) ui();
        else if (a==892||a==896) ref();
        else if(a==8||a==12) logout();
        else if(a==5) add();
        else if(a==6) send_money();
        else if(a==11) addre();
        else if(a==7) cashout();
        else if(a==10) delet();
        else if(a==9) show ();
    }


    return 0;
}
