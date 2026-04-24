#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 100

// Structure for account details
struct Account {
    int pin;
    double balance;
};

// Function prototypes
int verifyPIN(struct Account accounts[], int numAccounts);
void displayMenu(struct Account *acc);
void checkBalance(struct Account *acc);
void withdrawCash(struct Account *acc);
void depositCash(struct Account *acc);
void loadAccounts(struct Account accounts[], int *numAccounts);
void saveAccounts(struct Account accounts[], int numAccounts);

int main() {
    struct Account accounts[MAX_ACCOUNTS];
    int numAccounts = 0;

    loadAccounts(accounts, &numAccounts);

    printf("Welcome to the ATM Simulation\n");

    int accIndex = verifyPIN(accounts, numAccounts);
    if(accIndex == -1) {
        printf("Too many failed attempts. Exiting...\n");
        return 0;
    }

    displayMenu(&accounts[accIndex]);
    saveAccounts(accounts, numAccounts);

    printf("Thank you for using the ATM!\n");
    return 0;
}

// Load accounts from file
void loadAccounts(struct Account accounts[], int *numAccounts) {
    FILE *fp = fopen("accounts.dat", "rb");
    if(fp == NULL) {
        // Default account if file not found
        accounts[0].pin = 1234;
        accounts[0].balance = 1000.0;
        *numAccounts = 1;
        return;
    }
    fread(numAccounts, sizeof(int), 1, fp);
    fread(accounts, sizeof(struct Account), *numAccounts, fp);
    fclose(fp);
}

// Save accounts to file
void saveAccounts(struct Account accounts[], int numAccounts) {
    FILE *fp = fopen("accounts.dat", "wb");
    fwrite(&numAccounts, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(struct Account), numAccounts, fp);
    fclose(fp);
}

// Verify user PIN
int verifyPIN(struct Account accounts[], int numAccounts) {
    int pin, attempts = 0;
    while(attempts < 3) {
        printf("Enter your 4-digit PIN: ");
        scanf("%d", &pin);
        for(int i=0; i<numAccounts; i++) {
            if(accounts[i].pin == pin) {
                printf("PIN verified successfully!\n");
                return i;
            }
        }
        printf("Incorrect PIN! Try again.\n");
        attempts++;
    }
    return -1; // Too many failed attempts
}

// Display ATM menu using switch-case
void displayMenu(struct Account *acc) {
    int choice;
    do {
        printf("\n--- ATM Menu ---\n");
        printf("1. Check Balance\n");
        printf("2. Withdraw Cash\n");
        printf("3. Deposit Cash\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                checkBalance(acc);
                break;
            case 2:
                withdrawCash(acc);
                break;
            case 3:
                depositCash(acc);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-4.\n");
        }
    } while(choice != 4);
}

// Check balance
void checkBalance(struct Account *acc) {
    printf("Your current balance is: $%.2f\n", acc->balance);
}

// Withdraw cash
void withdrawCash(struct Account *acc) {
    double amount;
    printf("Enter amount to withdraw: $");
    scanf("%lf", &amount);

    if(amount <= 0) {
        printf("Invalid amount!\n");
    } else if(amount > acc->balance) {
        printf("Insufficient balance!\n");
    } else {
        acc->balance -= amount;
        printf("Withdrawal successful! New balance: $%.2f\n", acc->balance);
    }
}

// Deposit cash
void depositCash(struct Account *acc) {
    double amount;
    printf("Enter amount to deposit: $");
    scanf("%lf", &amount);

    if(amount <= 0) {
        printf("Invalid amount!\n");
    } else {
        acc->balance += amount;
        printf("Deposit successful! New balance: $%.2f\n", acc->balance);
    }
}