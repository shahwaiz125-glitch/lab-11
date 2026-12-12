#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
}Rental;

int main(){

    //fixed fleet size
    int economy = 25;
    int sedan = 20;
    int luxury =15; 

    Rental* cars = NULL;
    int count = 0;
    char choice;
    do{
        Rental* temp = (Rental*)realloc(cars,(count +1)*sizeof(Rental));

        count++;

        printf("Do you want to add another rental(y = yes | press any other key to exit\n)");
        scanf(" %c", &choice);
       
    }while(choice == 'y' || choice == 'Y');

    Rental* p = cars;
    for(int i=0; i<count;i++){

        printf("Enter customer name:\n");
        fgets(cars->customerName,sizeof(cars->customerName),stdin);
        cars->customerName[strcspn(cars->customerName,"\n")] = '\0';

        printf("Enter car type(E= Economy , S= Sedan , L= Luxury):\n");
        scanf(" %c", &cars->carType);
        if(cars->carType == 'E' || cars->carType == 'e'){
            economy -- ;
            do{
                if(economy < 0){
                    printf("Economy vehicles already rented - enter a differnt type)\n");
                    scanf(" %c", &cars->carType);
                }
            }while(cars->carType != 'E' || cars->carType != 'e');

        }else if(cars->carType == 'S' || cars->carType == 's'){
            sedan --;
            do{
                if(economy < 0){
                    printf("sedan vehicles already rented - enter a differnt type\n");
                    scanf(" %c", &cars->carType);
                }
            }while(cars->carType != 'S' || cars->carType != 's');

        }else if(cars->carType == 'l' || cars->carType == 'L'){
            luxury--;
            do{
                if(economy < 0){
                    printf("luxury vehicles already rented - enter a differnt type\n");
                    scanf(" %c", &cars->carType);
                }
            }while(cars->carType != 'L' || cars->carType != 'l');
        }

        printf("Enter duration of rental(days):\n");
        scanf(" %d", &cars->duration);

        do{
            printf("Enter unit(H=hours, D = days):\n");
            scanf(" %c", &cars->unit);

            if(cars->unit != 'H' || cars->unit != 'h' || cars->unit != 'D' || cars->unit != 'd'){
                printf("Invalid Unit - Enter again\n");
            }
        }while(cars->unit != 'H' || cars->unit != 'h' || cars->unit != 'D' || cars->unit != 'd');

        p++;
    }

    p = cars;
    //task 3:total rental,highest rental
    int totalRentalTime=0;
    int total_time[count];
    int highest =0;
    int index =-1;
    for(int i=0; i<count;i++){
        if(cars->unit != 'H' || cars->unit != 'h'){
            totalRentalTime = cars->duration;
            total_time[i] = cars->duration;
        }else{
            total_time[i] = cars->duration * 24;
            totalRentalTime = (total_time[i])/cars->duration;
        }

        if(total_time[i] >highest){
            highest = total_time[i];
            index =i;
        }
        p++;
    }
    printf("highest rental time of %d by customer %s\n",highest , cars[index].customerName);

    //task3, 5 and 6: cost per customer and discount and sales tax
    p = cars;
    float discount = 0;
    float total_rev = 0.0;
    for(int i=0; i<count;i++){
        if(cars->unit != 'H' || cars->unit != 'h'){
            if(cars->carType == 'E' || cars->carType == 'e'){
                cars->totalCost = cars->duration * 500;
            }else if(cars->carType == 'S' || cars->carType == 's'){
                cars->totalCost = cars->duration * 750;
            }else if(cars->carType == 'L' || cars->carType == 'l'){
                cars->totalCost = cars->duration * 1500;
            }
        }else{
            if(cars->carType == 'E' || cars->carType == 'e'){
                cars->totalCost = cars->duration * 8000;
            }else if(cars->carType == 'S' || cars->carType == 's'){
                cars->totalCost = cars->duration * 10000;
            }else if(cars->carType == 'L' || cars->carType == 'l'){
                cars->totalCost = cars->duration * 15000;
            }
            //discount in days only
            if(cars->duration >7){
                printf("you get a discount of 10 percent\n");
                discount = 10.0;
                cars->totalCost *= 90/100;
            }else if(cars->duration >3 && cars->duration <= 7){
                printf("you get a discount of 5 percent\n");
                discount = 5.0;
                cars->totalCost *= 95/100;
            }
        }
        cars->totalCost *= 116/100;
        total_rev += cars->totalCost;
        p++;
    }

    //task 7 
    p = cars;
    int total_dur=0;
    float avg_dur;
    float total_E =0.0;
    float total_S =0.0;
    float total_L =0.0;
    
    for(int i =0; i<count;i++){
        //total duration
        if(cars->unit != 'H' || cars->unit != 'h'){
            total_dur += cars->duration;
        }else{
            total_dur += cars->duration*24;
        }
        //revenue earned by each
        if(cars->carType == 'E' || cars->carType == 'e'){
            total_E += cars->totalCost;
        }else if(cars->carType == 'S' || cars->carType == 's'){
            total_S += cars->totalCost;
        }else if(cars->carType == 'L' || cars->carType == 'l'){
            total_L += cars->totalCost;
        }
        p++;
    }
    avg_dur = total_dur/count;

    printf("====================REPORT====================\n");
    printf("Total revenue for the day: %.2f\n", total_rev);
    printf("Average rental duration: %.2f\n",avg_dur);
    printf("Total cost for car type economy: %.2f\n",total_E);
    printf("Total cost for car type sedan: %.2f\n",total_S);
    printf("Total cost for car type luxury: %.2f\n",total_L);
    printf("====================REPORT====================\n\n");

    //task 9 display
    printf("====================INVOICE====================\n");
    for(int i =0; i<count;i++){
        printf("%d. customer name: %s , Car type: %c , Duration : %d%c , Total bill: %f\n",i+1 ,cars->customerName, cars->carType ,cars->duration,cars->unit, cars->totalCost);
    }
    printf("====================THANK YOU===================\n");
}