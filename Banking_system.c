#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure for a bank account
struct Account {
    int accountNumber;
    char name[100];
    double balance;
};

// Global array to store accounts and a counter for the number of accounts
struct Account accounts[100];
int numAccounts = 0;

// Function prototypes
void createAccount();
void viewAccount();
void deposit();
void withdraw();
void viewAllAccounts();
void deleteAccount();
int findAccount(int accountNumber);

int main() {
    int choice;

    while (1) {
        printf("\n--- Banking System Menu ---\n");
        printf("1. Create a new account\n");
        printf("2. View an account\n");
        printf("3. Deposit money\n");
        printf("4. Withdraw money\n");
        printf("5. View all accounts\n");
        printf("6. Delete an account\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                viewAccount();
                break;
            case 3:
                deposit();
                break;
            case 4:
                withdraw();
                break;
            case 5:
                viewAllAccounts();
                break;
            case 6:
                deleteAccount();
                break;
            case 7:
                printf("Thank you for using the banking system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function to create a new account
void createAccount() {
    if (numAccounts >= 100) {
        printf("Maximum number of accounts reached.\n");
        return;
    }

    struct Account newAccount;
    printf("Enter name: ");
    scanf(" %[^\n]", newAccount.name);
    printf("Enter initial deposit: ");
    scanf("%lf", &newAccount.balance);

    newAccount.accountNumber = numAccounts + 1;
    accounts[numAccounts] = newAccount;
    numAccounts++;

    printf("Account created successfully. Your account number is %d\n", newAccount.accountNumber);
}

// Function to find an account by account number
int findAccount(int accountNumber) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1; // Not found
}

// Function to view a single account's details
void viewAccount() {
    int accountNumber;
    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccount(accountNumber);
    if (index != -1) {
        printf("\n--- Account Details ---\n");
        printf("Account Number: %d\n", accounts[index].accountNumber);
        printf("Name: %s\n", accounts[index].name);
        printf("Balance: %.2f\n", accounts[index].balance);
    } else {
        printf("Account not found.\n");
    }
}

// Function to deposit money into an account
void deposit() {
    int accountNumber;
    double amount;
    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccount(accountNumber);
    if (index != -1) {
        printf("Enter amount to deposit: ");
        scanf("%lf", &amount);
        if (amount > 0) {
            accounts[index].balance += amount;
            printf("Deposit successful. New balance: %.2f\n", accounts[index].balance);
        } else {
            printf("Invalid deposit amount.\n");
        }
    } else {
        printf("Account not found.\n");
    }
}

// Function to withdraw money from an account
void withdraw() {
    int accountNumber;
    double amount;
    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccount(accountNumber);
    if (index != -1) {
        printf("Enter amount to withdraw: ");
        scanf("%lf", &amount);
        if (amount > 0 && amount <= accounts[index].balance) {
            accounts[index].balance -= amount;
            printf("Withdrawal successful. New balance: %.2f\n", accounts[index].balance);
        } else if (amount > accounts[index].balance) {
            printf("Insufficient balance.\n");
        } else {
            printf("Invalid withdrawal amount.\n");
        }
    } else {
        printf("Account not found.\n");
    }
}

// Function to view all accounts
void viewAllAccounts() {
    if (numAccounts == 0) {
        printf("No accounts to display.\n");
        return;
    }

    printf("\n--- All Account Holders ---\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("Account Number: %d, Name: %s, Balance: %.2f\n",
               accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
    }
}

// Function to delete an account
void deleteAccount() {
    int accountNumber;
    printf("Enter account number to delete: ");
    scanf("%d", &accountNumber);

    int index = findAccount(accountNumber);
    if (index != -1) {
        // Shift all subsequent elements to the left
        for (int i = index; i < numAccounts - 1; i++) {
            accounts[i] = accounts[i + 1];
        }
        numAccounts--;
        printf("Account deleted successfully.\n");
    } else {
        printf("Account not found.\n");
    }
}
