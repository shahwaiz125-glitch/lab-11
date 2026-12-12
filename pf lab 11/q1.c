#include<stdio.h>
#include<string.h>
typedef struct{
        char customerName[30];
        int cardNumber;
        int cupsBought;
        float totalSpent;
    }LoyaltyCard;

void printCard(LoyaltyCard c){
    printf("============================\n");
    printf("BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name :%s\n",c.customerName);
    printf("Card # :%d\n",c.cardNumber);
    printf("Cups :%d\n",c.cupsBought);
    printf("Spent :%.2f\n",c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup){
    
    c->cupsBought +=cups;
    c->totalSpent = (pricePerCup*cups);
}

int main(){

    //data of member 1
    LoyaltyCard member1;

    printf("enter member1 name:\n");
    fgets(member1.customerName,sizeof(member1.customerName),stdin);
    member1.customerName[strcspn(member1.customerName,"\n")] = '\0';

    printf("enter member1 card number:\n");
    scanf(" %d",&member1.cardNumber);
    printf("enter member1 cups bought:\n");
    scanf(" %d",&member1.cupsBought);
    printf("enter member 1total spent:\n");
    scanf(" %f",&member1.totalSpent);

    //data of member 2
    LoyaltyCard member2;

    printf("enter member2 name:\n");
    fgets(member2.customerName,sizeof(member2.customerName),stdin);
    member2.customerName[strcspn(member2.customerName,"\n")]='\0';

    printf("enter member2 card number:\n");
    scanf(" %d",&member2.cardNumber);
    printf("enter member2 cups bought:\n");
    scanf(" %d",&member2.cupsBought);
    printf("enter member2 1total spent:\n");
    scanf(" %f",&member2.totalSpent);

    //who bought more cups
    if(member1.cupsBought > member2.cupsBought){
        printf("member 1 has bought more cups\n");
    }else if(member2.cupsBought > member1.cupsBought){
        printf("member 2 has bought more cups\n");
    }else{
        printf("both members bought same amount of cups\n");
    }
    printf("\n");

    printCard(member1);
    printf("\n");
    printCard(member2);
    printf("\n");

    float avg1 = 0;
    avg1 = member1.totalSpent/member1.cupsBought;
    printf("average spent per cup for member 1: %f\n",avg1);

    printf("\n");

    float avg2=0;
    avg2 = member2.totalSpent/member2.cupsBought;
    printf("average spent per cup for member 2: %f\n",avg2);

    printf("\n");

    switch(member1.cupsBought){
        case 0 ... 9:
            printf("Bronze\n");
            break;
        case 10 ... 24:
            printf("Silver\n");
            break;
        case 25 ... 49:
            printf("Gold\n");
            break;
        default:
            printf("Platinum\n");
    }

    printf("\n");

    switch(member2.cupsBought){
        case 0 ... 9:
            printf("Bronze\n");
            break;
        case 10 ... 24:
            printf("Silver\n");
            break;
        case 25 ... 49:
            printf("Gold\n");
            break;
        default:
            printf("Platinum\n");
    }

    printf("\n");

    int bonus1=0;
    int x = member1.cupsBought;
    while(x >= 10){
        bonus1++;
        x-=10;
    }
    addCups(&member1, x , avg1);

    int bonus2 =0;
    int y = member2.cupsBought;
    while(y >= 10){
        bonus2++;
        y-=10;
    }
    addCups(&member2, bonus2 , 0.0);

    printCard(member1);
    printf("\n");
    printCard(member2);
}