#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    int day;
    int mon;
    int year;
}Date;

typedef struct{
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
}Checkout;

void calculateDueDate(Checkout *c) {
    // Array of days in each month (index 1 = Jan, 12 = Dec)
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    c->dueDate.day = c->checkoutTime.day + c->returnDueDays;
    c->dueDate.mon = c->checkoutTime.mon;
    c->dueDate.year = c->checkoutTime.year;

    while(c->dueDate.day> daysInMonth[(c->dueDate.mon)+1]){
        int maxdays = daysInMonth[(c->dueDate.mon)+1];
        if(c->dueDate.mon == 2 && (c->dueDate.year % 4 == 0 && c->dueDate.year % 100 != 0 || c->dueDate.year % 400 == 0)){
            maxdays = 29;
        }
        if(c->dueDate.day <=maxdays){
            break;
        }
        c->dueDate.day -= maxdays;
        c->dueDate.mon++;

        if(c->dueDate.mon>12){
            c->dueDate.mon =1;
            c->dueDate.year ++;
        }
    }

}

int main(){
    printf("enter number of records\n");
    int n;
    scanf(" %d", &n);

    Checkout* check = (Checkout*)malloc(n*sizeof(Checkout));
    Checkout *p = check;
    Checkout* t =check;
    //entering checkout data
    for(int i=0; i<n;i++){

        printf("enter book title\n");
        scanf(" %s",check->bookTitle);

        do{
            printf("enter checkout date(day month year)\n");
            scanf(" %d%d%d", &check->checkoutTime.day, &check->checkoutTime.mon, &check->checkoutTime.year);
            if((check->checkoutTime.day <= 0 || check->checkoutTime.day> 31) || (check->checkoutTime.mon <=0 || check->checkoutTime.mon >12)){
                printf("invalid date\n");
            }
        }while((check->checkoutTime.day <= 0 || check->checkoutTime.day> 31) || (check->checkoutTime.mon <=0 || check->checkoutTime.mon >12));

        printf("enter return due date\n");
        scanf(" %d", &check->returnDueDays);

        printf("enter memberID\n");
        scanf(" %s",check->memberID);
        char temp[10];
        if(i == n-1){
            for(int i=0;i<n;i++){
                int count =0;
                int found ;
                for(int j=1;j<n;j++){
                    if(strcmp(check[i].memberID,check[j].memberID) == 0){
                        count ++;
                        found =j;
                    }
                    if(count > 3){
                        printf("cannot have more than 3 books for the same member\n");
                            printf("enter a new member id\n");
                            scanf(" %s",temp);
                            strcpy(check[j].memberID,temp);
                    }
                }
            }
        }

        check++;
    }
    
    t =check;
    check = p;

    //calculating due date
    for(int i=0; i<n; i++){
        calculateDueDate(check);
        check++;
    }

    int choice;
    printf("do you want to enter new checkouts(1 =yes 0 = No)\n");
    scanf(" %d", &choice);

    if(choice ==0){
    }else if(choice == 1){
        printf("how many checkouts do you want to add?\n");
        int no_checkouts;
        scanf(" %d", &no_checkouts);
        n+=no_checkouts;
        //realloc
        Checkout* check = (Checkout*)realloc(p,n*sizeof(Checkout));
        if(check == NULL){
            printf("realloc failed\n");
            free(p);
            return 1;
        }
        //entering new data
        p=check;
        check = p + (n - no_checkouts);

        for(int i=n-no_checkouts; i<n;i++){

            printf("enter book title\n");
            scanf(" %s",check->bookTitle);

            do{
                printf("enter checkout date(day month year)\n");
                scanf(" %d%d%d", &check->checkoutTime.day, &check->checkoutTime.mon, &check->checkoutTime.year);
                if((check->checkoutTime.day <= 0 || check->checkoutTime.day> 31) || (check->checkoutTime.mon <=0 || check->checkoutTime.mon >12)){
                    printf("invalid date\n");
                }
            }while((check->checkoutTime.day <= 0 || check->checkoutTime.day> 31) || (check->checkoutTime.mon <=0 || check->checkoutTime.mon >12));

            printf("enter return due date\n");
            scanf(" %d", &check->returnDueDays);

            printf("enter memberID\n");
            scanf(" %s",check->memberID);
            char temp[10];
            if(i == n-1){
                for(int i=0;i<n;i++){
                    int count =0;
                    int found ;
                    for(int j=1;j<n;j++){
                        if(strcmp(check[i].memberID,check[j].memberID) == 0){
                            count ++;
                            found =j;
                        }
                        if(count > 3){
                            printf("cannot have more than 3 books for the same member\n");
                                printf("enter a new member id\n");
                                scanf(" %s",temp);
                                strcpy(check[j].memberID,temp);
                        }
                    }
                }
            }
            calculateDueDate(check);
            check++;
        }
    }
    check=p;

    char return_id[10];
    char return_title[50];
    int foundIdx =-1;
    printf("enter member id of the book returned(x = no return)\n");
    scanf(" %s",return_id);

    if(strcmp(return_id, "x") != 0 && n>0 ){
        printf("enter book title\n");
        scanf(" %s",return_title);

        for(int i=0; i<n-1;i++){
            if(strcmp(check[i].memberID,return_id) == 0 && strcmp(check[i].bookTitle,return_title)==0){
                foundIdx = i;
                break;
            }
        }
        
        if(foundIdx = -1){
            printf("Not found\n");
        }else{
            for(int i =foundIdx;i<n-1;i++){
                check[i] = check[i+1];
            }
            n--;
            if(n == 0){
                free(check);
                p =NULL;
                check = NULL;
            }else{
                Checkout* re_check = (Checkout*)realloc(check,n*sizeof(Checkout));
                if(re_check == NULL){
                    check = re_check;
                }else{
                    printf("memory allocation failed\n");
                    p =re_check;
                    check = p;
                }
            }
            printf("book %s returned sucessfully\n",return_id);
        }
    }

    Date today;
    do{
        printf("enter current date\n");
        scanf(" %d%d%d", &today.day, &today.mon, &today.year);
        if((today.day <= 0 || today.day> 31) || (today.mon <=0 || today.mon >12)){
            printf("invalid date\n");
        }
    }while((today.day <= 0 || today.day> 31) || (today.mon <=0 || today.mon >12));

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    check = p;
    for (int i = 0; i < n; i++) {
        Date d = check->dueDate;
        int lateDays = 0;

        while (d.year < today.year ||
              (d.year == today.year && d.mon < today.mon) ||
              (d.year == today.year && d.mon == today.mon && d.day < today.day)) {
            lateDays++;
            d.day++;

            int maxDays = daysInMonth[d.mon];
            if (d.mon == 2 && ((d.year % 4 == 0 && d.year % 100 != 0) || (d.year % 400 == 0))) {
                maxDays = 29;
            }
            if (d.day > maxDays) {
                d.day = 1;
                d.mon++;
                if (d.mon > 12) {
                    d.mon = 1;
                    d.year++;
                }
            }
        }

        if (lateDays > 0) {
            printf("A fine of Rs. %d for late book '%s' (Member ID: %s)\n",
                   lateDays * 20, check->bookTitle, check->memberID);
        }
        check++;
    }

    // 6. Task 8: Books checked out per member (using pointer traversal, no duplicates)
    check = p;
    for (int i = 0; i < n; i++) {
        int alreadyPrinted = 0;
        Checkout *prev = p;
        for (int k = 0; k < i; k++) {
            if (strcmp(check->memberID, prev->memberID) == 0) {
                alreadyPrinted = 1;
                break;
            }
            prev++;
        }

        if (!alreadyPrinted) {
            int count = 0;
            Checkout *scan = p;
            for (int j = 0; j < n; j++) {
                if (strcmp(check->memberID, scan->memberID) == 0) {
                    count++;
                }
                scan++;
            }
            printf("ID %s has %d book(s)\n", check->memberID, count);
        }
        check++;
    }

    check =p;
    for(int i=0; i<n;i++){
        printf("%d. Book Title: %s , MemberId: %s ,checkout time: %d/%d/%d, due days:%d, Due date: %d/%d/%d\n",i+1,check->bookTitle,check->memberID,check->checkoutTime.day,check->checkoutTime.mon,check->checkoutTime.year,check->returnDueDays,check->dueDate.day,check->dueDate.mon,check->dueDate.year);
        check++;
    }
    free(p);
}