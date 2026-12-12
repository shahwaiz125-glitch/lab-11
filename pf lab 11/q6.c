#include<stdio.h>
#include<stdlib.h>

typedef struct{
    int hour;
    int min;
    float temperature;
}Reading;


int main(){
    int n;
    printf("Enter number of readings\n");
    scanf(" %d", &n);
    Reading* read = (Reading*)malloc(n*sizeof(Reading));
    if(read == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }

    //input readings
    Reading *p = read;
    for(int i = 0; i< n;i++){
        do{
            printf("enter hour:\n");
            do{
                scanf("%d", &read->hour);
                if(read->hour <0 || read->hour > 23){
                    printf("invalid hour- enter again\n");
                }
            }while(read->hour < 0 || read->hour > 23);

            printf("enter minute:\n");
            do{
                scanf("%d", &read->min);
                if(read->min <0 || read->min > 59){
                    printf("invalid minute- enter again\n");
                }
            }while(read->min <0 || read->min > 59);
            

            if(i >0){
                if((read-1)->hour > read->hour || (read-1)->hour==read->hour && (read-1)->min > read->min){
                    printf("previous time cant be larger than current\n");
                }
            }
    }while(i>0 && (read-1)->hour > read->hour || (read-1)->hour==read->hour && (read-1)->min > read->min);
    read++;
    }

    read = p;
    for(int i = 0; i< n;i++){
        printf("enter temperature:\n");
            do{
                scanf("%f", &read->temperature);
                if(read->temperature>60){
                    printf("invalid temperature- enter again\n");
                }
            }while(read->temperature>60);
        read++;
    }
    
    read = p;

    printf("Enter number of additional readings(0 if none):\n");
    int ext;
    scanf("%d",&ext);
    n+=ext;

    if(ext >0){
        //reallocating
        Reading * read = (Reading*)realloc(read,n * sizeof(Reading));
        if(read == NULL){
            printf("memory reallocation failed\n");
            free(p);
            return 1;
        }
        p=read;
        read = p+(n-ext);
        Reading* t = read;
        //addiding additional hour and min
        for(int i =(n-ext);i<n;i++){

            do{
                printf("enter hour:\n");
                do{
                    scanf("%d", &read->hour);
                    if(read->hour <0 || read->hour > 23){
                        printf("invalid hour- enter again\n");
                    }
                }while(read->hour < 0 || read->hour > 23);

                printf("enter minute:\n");
                do{
                    scanf("%d", &read->min);
                    if(read->min <0 || read->min > 59){
                        printf("invalid minute- enter again\n");
                    }
                }while(read->min <0 || read->min > 59);
                if(i >0){
                    if((read-1)->hour > read->hour || (read-1)->hour==read->hour && (read-1)->min > read->min){
                        printf("previous time cant be larger than current\n");
                    }
                }
                
        }while(i>0 && (read-1)->hour > read->hour || (read-1)->hour==read->hour && (read-1)->min > read->min);
        read++;
        }
        //adding additional temp
        read = t;
        for(int i =(n-ext);i<n;i++){
            printf("enter temperature:\n");
                do{
                    scanf("%f", &read->temperature);
                    if(read->temperature>60){
                        printf("invalid temperature- enter again\n");
                    }
                }while(read->temperature>60);
            read++;
        }

    }else{
        printf("no reallocation\n");
    }
    //highest and lowest
    read =p;
    float highest = read->temperature;
    float lowest =read->temperature;
    Reading* highidx = p;
    Reading* lowidx = p;
    float highalert;
    float lowalert;
    printf("enter high alert threshold:\n");
    scanf(" %f",highalert);
    printf("enter low alert threshold:\n");
    scanf(" %f",lowalert);
    int counthigh=0;
    int countlow=0;
    for(int i=0;i<n;i++){
        if(read->temperature >highest){
            highest = read->temperature;
            highidx = read;
        }
        if(read->temperature < lowest){
            lowest = read->temperature;
            lowidx = read;
        }
        if(read->temperature>highalert){
            counthigh++;
        }else if(read->temperature<lowalert){
            countlow++;
        }
        read++;
    }
    read = highidx;
    printf("highest temperature at hour %d and minute %d.\n",read->hour,read->min);
    printf("readings above high threshold : %d\n",counthigh);

    read = lowidx;
    printf("lowest temperature at hour %d and minute %d.\n",read->hour,read->min);
    printf("readings below low threshold : %d\n",countlow);

    read = p;
    //average temperature
    float total=0;
    float avg;
    for(int i=0;i<n;i++){
        total += read->temperature;
        read++;
    }
    avg = total/n;
    printf("An average temperature of %.2f with tempratures range of %.2f(%f - %f).",avg,highest-lowest,lowest,highest);

    read = p;
    //change of 5 btw two consecutive
    for(int i = 0;i<n;i++){
        if(i>0){
            if((read->temperature - (read-1)->temperature)>5 || (read->temperature - (read-1)->temperature) < -5){
                printf("Change of more than 5 detected between hour:%d min:%d and hour:%d min:%d.",(read-1)->hour,(read-1)->min,read->hour,read->min);
            }
        }
        read++;
    }

    read =p;

    //consecutive readings above high
    
    int high_count=0;
    int count =0;
    for(int i=0;i<n;i++){
            if(read->temperature > highalert){
                count++;
                if(count>high_count){
                    high_count = count;
                }
            }else{
                count =0;
            }
        read++;
    }
    printf("longest consecutive streak of temperature above threshold:%d\n",high_count);

    read=p;
    //delete in correct using realloc
    printf("Do you want to delete a reading (1= yes , 0 = no)");
    int choice;
    scanf(" %d", &choice);
    
    if(choice == 1 && n>0){
        printf("enter the reading number you want to delete:\n");
        int del;
        do{
            scanf("%d", &del);
            if(del<1 || del>n){
                printf("invalid number\n");
            }
        }while(del<1 || del>n);

        read = p+(del -1);
        for(int i = del -1; i<n-1;i++){
            *read = *(read+1);
            read++;
        }
        n--;
        if(n>0){
            read = p;
            read = (Reading*)realloc(read,n*sizeof(Reading));
            if(read == NULL){
                printf("memory reallocation failed\n");
                free(p);
                return 1;
            }else{
                free(p);
                p =NULL;
            }
        }
        printf("reading deleted succesfully\n");
    }

    read =p;
    //display all
    for(int i =0;i<n;i++){
        printf("%d: hour: %2d minute: %2d temperature: %.2f\n",i+1,read->hour,read->min,read->temperature);
        read++;
    }
    free(p);
}