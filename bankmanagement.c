#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct BankAccount {
    int accountNumber;
    char name[50];
    float balance;
};

void createAccount() {
    struct BankAccount acc;
    FILE *fp = fopen("bank.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNumber);
    printf("Enter Name: ");
    scanf("%s", acc.name);
    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void displayAccounts() {
    struct BankAccount acc;
    FILE *fp = fopen("bank.txt", "r");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("\n--- Account Details ---\n");
    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("Account Number: %d\n", acc.accountNumber);
        printf("Name: %s\n", acc.name);
        printf("Balance: %.2f\n\n", acc.balance);
    }
    fclose(fp);
}

int main() {
    int choice;
    while (1) {
        printf("\nBank Management System\n");
        printf("1. Create Account\n");
        printf("2. Display Accounts\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAccounts(); break;
            case 3: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

