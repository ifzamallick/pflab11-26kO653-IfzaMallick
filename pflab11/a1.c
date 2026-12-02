#include <stdio.h>
#include <string.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {

    printf("BREW HAVEN LOYALTY CARD\n");

    printf("Name : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups : %d\n", c.cupsBought);
    printf("Spent : Rs %.2f\n", c.totalSpent);
   

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {    c->cupsBought += cups;
  c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard c1, c2;

    printf("Enter details for Card 1:\n");
    printf("Name: ");
    fgets(c1.customerName, 30, stdin);
    c1.customerName[strcspn(c1.customerName, "\n")] = '\0';
    printf("Card Number: ");
    scanf("%d", &c1.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &c1.cupsBought);
    printf("Total Spent: ");
    scanf("%f", &c1.totalSpent);
    getchar();

    printf("\nEnter details for Card 2:\n");
    printf("Name: ");
    fgets(c2.customerName, 30, stdin);
    c2.customerName[strcspn(c2.customerName, "\n")] = '\0';
    printf("Card Number: ");
    scanf("%d", &c2.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &c2.cupsBought);
    printf("Total Spent: ");
    scanf("%f", &c2.totalSpent);

    printf("\n");
    if (c1.cupsBought > c2.cupsBought) {
        printf("%s bought more cups.\n\n", c1.customerName);
    } else if (c2.cupsBought > c1.cupsBought) {
        printf("%s bought more cups.\n\n", c2.customerName);
    } else {
        printf("Both customers bought the same number of cups.\n\n");
    }

    printCard(c1);
    printCard(c2);

    float avg1 = (c1.cupsBought > 0) ? (c1.totalSpent / c1.cupsBought) : 0;
    float avg2 = (c2.cupsBought > 0) ? (c2.totalSpent / c2.cupsBought) : 0;
    printf("Average spent per cup (%s): Rs. %.2f\n", c1.customerName, avg1);
    printf("Average spent per cup (%s): Rs. %.2f\n\n", c2.customerName, avg2);

    printf("Tier for%s: ", c1.customerName);
    switch (c1.cupsBought / 10) {
        case 0:
            printf("Bronze\n");
            break;
        case 1:
        case 2:
            if (c1.cupsBought <= 24)
                printf("Silver\n");
            else
                printf("Gold\n");
            break;
        case 3:
        case 4:
            printf("Gold\n");
            break;
        default:
            printf("Platinum\n");
            break;
    }

    printf("Tier for %s: ", c2.customerName);
    switch (c2.cupsBought / 10) {
        case 0:
            printf("Bronze\n");
            break;
        case 1:
        case 2:
            if (c2.cupsBought <= 24)
                printf("Silver\n");
            else
                printf("Gold\n");
            break;
        case 3:
        case 4:
            printf("Gold\n");
            break;
        default:
            printf("Platinum\n");
            break;
    }

    int extra1, extra2;
    float rate1, rate2;

    printf("\nEnter new cups and price per cup for %s: ", c1.customerName);
    scanf("%d %f", &extra1, &rate1);
    addCups(&c1, extra1, rate1);

    printf("Enter new cups and price per cup for %s: ", c2.customerName);
    scanf("%d %f", &extra2, &rate2);
    addCups(&c2, extra2, rate2);

    int temp1 = c1.cupsBought;
    while (temp1 >= 10) {
        c1.cupsBought++;
        temp1 -= 10;
    }

    int temp2 = c2.cupsBought;
    while (temp2 >= 10) {
        c2.cupsBought++;
        temp2 -= 10;
    }

    printf("\nCards after adding cups and bonus:\n");
    printCard(c1);
    printCard(c2);

    return 0;
}