#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-15s | %-20s | %-20s\n", "Field", "Order 1", "Order 2");
    printf("-------------------------------------------------------------\n");
    printf("%-15s | %-20d | %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-15s | %-20s | %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-15s | %-20s | %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-15s | %-20s | %-20s\n", "City", a->address.city, b->address.city);
    printf("%-15s | %-20s | %-20s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-15s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-15s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-15s | %-20c | %-20c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-15s | %-20.2f | %-20.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder o1, o2;

    printf("Enter details for Order 1:\n");
    printf("Order ID: ");
    scanf("%d", &o1.orderID);
    getchar();
    printf("Customer Name: ");
    fgets(o1.customerName, 30, stdin);
    o1.customerName[strcspn(o1.customerName, "\n")] = '\0';
    printf("Street: ");
    fgets(o1.address.street, 40, stdin);
    o1.address.street[strcspn(o1.address.street, "\n")] = '\0';
    printf("City: ");
    fgets(o1.address.city, 30, stdin);
    o1.address.city[strcspn(o1.address.city, "\n")] = '\0';
    printf("Postal Code: ");
    scanf("%s", o1.address.postalCode);
    printf("Order Time (hh mm ss): ");
    scanf("%d %d %d", &o1.orderTime.hour, &o1.orderTime.minute, &o1.orderTime.second);
    printf("Pizza Size (S/M/L): ");
    scanf(" %c", &o1.pizzaSize);
    printf("Price: ");
    scanf("%f", &o1.price);

    printf("\nEnter details for Order 2:\n");
    printf("Order ID: ");
    scanf("%d", &o2.orderID);
    getchar();
    printf("Customer Name: ");
    fgets(o2.customerName, 30, stdin);
    o2.customerName[strcspn(o2.customerName, "\n")] = '\0';
    printf("Street: ");
    fgets(o2.address.street, 40, stdin);
    o2.address.street[strcspn(o2.address.street, "\n")] = '\0';
    printf("City: ");
    fgets(o2.address.city, 30, stdin);
    o2.address.city[strcspn(o2.address.city, "\n")] = '\0';
    printf("Postal Code: ");
    scanf("%s", o2.address.postalCode);
    printf("Order Time (hh mm ss): ");
    scanf("%d %d %d", &o2.orderTime.hour, &o2.orderTime.minute, &o2.orderTime.second);
    printf("Pizza Size (S/M/L): ");
    scanf(" %c", &o2.pizzaSize);
    printf("Price: ");
    scanf("%f", &o2.price);

    int cmp = 0;
    for (int i = 0; o1.address.city[i] != '\0' || o2.address.city[i] != '\0'; i++) {
        char ch1 = tolower(o1.address.city[i]);
        char ch2 = tolower(o2.address.city[i]);
        if (ch1 < ch2) {
            cmp = -1;
            break;
        } else if (ch1 > ch2) {
            cmp = 1;
            break;
        }
    }
    if (cmp == -1) {
        printf("\n%s comes first alphabetically.\n", o1.address.city);
    } else if (cmp == 1) {
        printf("\n%s comes first alphabetically.\n", o2.address.city);
    } else {
        printf("\nBoth cities are the same.\n");
    }

    int i = 0, valid1 = 1;
    while (o1.address.postalCode[i] != '\0') {
        if (!isdigit(o1.address.postalCode[i])) {
            valid1 = 0;
            break;
        }
        i++;
    }
    if (!valid1) {
        printf("Order 1 Postal Code: Invalid\n");
    }

    i = 0;
    int valid2 = 1;
    while (o2.address.postalCode[i] != '\0') {
        if (!isdigit(o2.address.postalCode[i])) {
            valid2 = 0;
            break;
        }
        i++;
    }
    if (!valid2) {
        printf("Order 2 Postal Code: Invalid\n");
    }

    int sec1 = o1.orderTime.hour * 3600 + o1.orderTime.minute * 60 + o1.orderTime.second;
    int sec2 = o2.orderTime.hour * 3600 + o2.orderTime.minute * 60 + o2.orderTime.second;
    if (sec1 < sec2) {
        printf("Order 1 was placed earlier.\n");
    } else if (sec2 < sec1) {
        printf("Order 2 was placed earlier.\n");
    } else {
        printf("Both orders were placed at the exact same time.\n");
    }

    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", o1.customerName, o2.customerName);
    swapOrders(&o1, &o2);
    printf("After swap: Order 1 = %s, Order 2 = %s\n", o1.customerName, o2.customerName);

    int mins;
    do {
        printf("\nEnter minutes to add (1-120): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 120);

    o1.deliveryTime = o1.orderTime;
    o1.deliveryTime.minute += mins;
    while (o1.deliveryTime.minute >= 60) {
        o1.deliveryTime.minute -= 60;
        o1.deliveryTime.hour += 1;
    }
    if (o1.deliveryTime.hour >= 24) {
        o1.deliveryTime.hour %= 24;
        printf("Order 1: Next day delivery\n");
    }

    o2.deliveryTime = o2.orderTime;
    o2.deliveryTime.minute += mins;
    while (o2.deliveryTime.minute >= 60) {
        o2.deliveryTime.minute -= 60;
        o2.deliveryTime.hour += 1;
    }
    if (o2.deliveryTime.hour >= 24) {
        o2.deliveryTime.hour %= 24;
        printf("Order 2: Next day delivery\n");
    }

    printComparison(&o1, &o2);

    struct PizzaOrder list[2] = {o1, o2};
    int maxIdx = 0;
    for (int j = 1; j < 2; j++) {
        if (list[j].price > list[maxIdx].price) {
            maxIdx = j;
        }
    }
    float diff = (o1.price > o2.price) ? (o1.price - o2.price) : (o2.price - o1.price);
    if (diff == 0) {
        printf("\nBoth orders have the same price.\n");
    } else {
        printf("\nOrder %d has the higher price by Rs. %.2f\n", maxIdx + 1, diff);
    }

    return 0;
}