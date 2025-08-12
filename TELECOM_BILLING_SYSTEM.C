#include <stdio.h>
#include <string.h>

#define LOCAL_RATE 0.05        // Local call rate per minute in dollars
#define INTERNATIONAL_RATE 0.10  // International call rate per minute in dollars
#define PREPAID_DISCOUNT 0.05    // Prepaid discount percentage
#define POSTPAID_TAX 0.10        // Tax for postpaid (10%)

struct Customer {
    int id;
    char name[50];
    char phone[15];
    float totalBill;
    int callDuration;    // in minutes
    char callType[20];   // Local or International
    char planType[20];   // Prepaid or Postpaid
};

// Function prototypes
void calculateBill(struct Customer *customer);
void displayBill(struct Customer customer);
void enterCustomerDetails(struct Customer *customer);

int main() {
    struct Customer customer;
    int choice;

    printf("===== Telecom Billing System =====\n");

    while (1) {
        printf("\n1. Enter Customer Details\n");
        printf("2. Calculate & Display Bill\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enterCustomerDetails(&customer);
                break;
            case 2:
                calculateBill(&customer);
                displayBill(customer);
                break;
            case 3:
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to enter customer details
void enterCustomerDetails(struct Customer *customer) {
    getchar();  // To consume the newline character left by previous input

    printf("Enter Customer ID: ");
    scanf("%d", &customer->id);
    getchar();  // Consume the newline character

    printf("Enter Customer Name: ");
    fgets(customer->name, sizeof(customer->name), stdin);
    customer->name[strcspn(customer->name, "\n")] = 0;  // Remove newline character

    printf("Enter Customer Phone Number: ");
    fgets(customer->phone, sizeof(customer->phone), stdin);
    customer->phone[strcspn(customer->phone, "\n")] = 0;  // Remove newline character

    printf("Enter Call Duration (in minutes): ");
    scanf("%d", &customer->callDuration);

    printf("Enter Call Type (Local/International): ");
    getchar();  // Consume the newline character
    fgets(customer->callType, sizeof(customer->callType), stdin);
    customer->callType[strcspn(customer->callType, "\n")] = 0;  // Remove newline character

    printf("Enter Plan Type (Prepaid/Postpaid): ");
    fgets(customer->planType, sizeof(customer->planType), stdin);
    customer->planType[strcspn(customer->planType, "\n")] = 0;  // Remove newline character

    customer->totalBill = 0;  // Initialize the total bill to 0
}

// Function to calculate the bill
void calculateBill(struct Customer *customer) {
    float ratePerMinute = 0;
    float discountOrTax = 0;

    // Determine rate based on call type (Local or International)
    if (strcmp(customer->callType, "Local") == 0) {
        ratePerMinute = LOCAL_RATE;
    } else if (strcmp(customer->callType, "International") == 0) {
        ratePerMinute = INTERNATIONAL_RATE;
    } else {
        printf("Invalid call type!\n");
        return;
    }

    // Calculate the basic bill (rate * duration)
    customer->totalBill = ratePerMinute * customer->callDuration;

    // Apply discounts or tax based on the plan type
    if (strcmp(customer->planType, "Prepaid") == 0) {
        discountOrTax = customer->totalBill * PREPAID_DISCOUNT;
        customer->totalBill -= discountOrTax;
    } else if (strcmp(customer->planType, "Postpaid") == 0) {
        discountOrTax = customer->totalBill * POSTPAID_TAX;
        customer->totalBill += discountOrTax;
    } else {
        printf("Invalid plan type!\n");
        return;
    }
}

// Function to display the bill
void displayBill(struct Customer customer) {
    printf("\n===== Customer Bill =====\n");
    printf("Customer ID: %d\n", customer.id);
    printf("Customer Name: %s\n", customer.name);
    printf("Phone Number: %s\n", customer.phone);
    printf("Call Duration: %d minutes\n", customer.callDuration);
    printf("Call Type: %s\n", customer.callType);
    printf("Plan Type: %s\n", customer.planType);
    printf("Total Bill: $%.2f\n", customer.totalBill);
}

