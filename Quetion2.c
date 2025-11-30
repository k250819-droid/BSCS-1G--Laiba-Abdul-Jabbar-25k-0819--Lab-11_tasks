#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100
#define MAX_ACCOUNTS 50

typedef struct {
    char date[11];
    char type[10];
    float amount;
} Transaction;

typedef struct {
    int accountNumber;
    char name[50];
    char accountType[20];
    float balance;
    char creationDate[11];
    char lastTransactionDate[11];
    Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;
} Account;

void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

float getInterestRate(char *type) {
    if (strcmp(type, "Savings") == 0) return 0.04;
    if (strcmp(type, "Fixed") == 0) return 0.07;
    return 0.0;
}

float getMinimumBalance(char *type) {
    if (strcmp(type, "Savings") == 0) return 1000;
    if (strcmp(type, "Current") == 0) return 5000;
    if (strcmp(type, "Fixed") == 0) return 10000;
    return 0;
}

void addTransaction(Account *acc, char *type, float amount) {
    if (acc->transactionCount < MAX_TRANSACTIONS) {
        Transaction *t = &acc->transactions[acc->transactionCount++];
        strcpy(t->type, type);
        t->amount = amount;
        getCurrentDate(t->date);
        strcpy(acc->lastTransactionDate, t->date);
    }
}

void createAccount(Account *acc) {
    printf("Enter Account Number: ");
    scanf("%d", &acc->accountNumber);
    getchar();
    printf("Enter Name: ");
    fgets(acc->name, sizeof(acc->name), stdin);
    acc->name[strcspn(acc->name, "\n")] = 0;
    printf("Enter Account Type (Savings / Current / Fixed): ");
    scanf("%s", acc->accountType);
    float minBalance = getMinimumBalance(acc->accountType);
    acc->balance = 0;
    acc->transactionCount = 0;
    getCurrentDate(acc->creationDate);
    strcpy(acc->lastTransactionDate, acc->creationDate);
    printf("Initial deposit (minimum %.2f): ", minBalance);
    float deposit;
    scanf("%f", &deposit);
    while (deposit < minBalance) {
        printf("Deposit must be at least %.2f: ", minBalance);
        scanf("%f", &deposit);
    }
    acc->balance += deposit;
    addTransaction(acc, "Deposit", deposit);
    printf("Account created successfully.\n");
}

void deposit(Account *acc) {
    float amount;
    printf("Enter deposit amount: ");
    scanf("%f", &amount);
    acc->balance += amount;
    addTransaction(acc, "Deposit", amount);
    printf("Deposit successful. New balance: %.2f\n", acc->balance);
}

void withdraw(Account *acc) {
    float amount;
    printf("Enter withdrawal amount: ");
    scanf("%f", &amount);
    float minBalance = getMinimumBalance(acc->accountType);
    if (acc->balance - amount < minBalance) {
        printf("Insufficient balance. Minimum balance %.2f must be maintained.\n", minBalance);
        return;
    }
    acc->balance -= amount;
    addTransaction(acc, "Withdrawal", amount);
    printf("Withdrawal successful. New balance: %.2f\n", acc->balance);
}

void displayAccount(Account acc) {
    printf("Account Number: %d\n", acc.accountNumber);
    printf("Name: %s\n", acc.name);
    printf("Type: %s\n", acc.accountType);
    printf("Balance: %.2f\n", acc.balance);
    printf("Created On: %s\n", acc.creationDate);
    printf("Last Transaction: %s\n", acc.lastTransactionDate);
    printf("Transaction History:\n");
    for (int i = 0; i < acc.transactionCount; i++) {
        printf("%s - %s - %.2f\n", acc.transactions[i].date, acc.transactions[i].type, acc.transactions[i].amount);
    }
}

int main() {
    Account accounts[MAX_ACCOUNTS];
    int count = 0;
    int choice;
    do {
        printf("\nMenu:\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Display Account\n5. Exit\nEnter choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            if (count < MAX_ACCOUNTS) {
                createAccount(&accounts[count++]);
            } else {
                printf("Maximum accounts reached.\n");
            }
        } else if (choice == 2) {
            int accNo, idx = -1;
            printf("Enter Account Number: ");
            scanf("%d", &accNo);
            for (int i = 0; i < count; i++) {
                if (accounts[i].accountNumber == accNo) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) deposit(&accounts[idx]);
            else printf("Account not found.\n");
        } else if (choice == 3) {
            int accNo, idx = -1;
            printf("Enter Account Number: ");
            scanf("%d", &accNo);
            for (int i = 0; i < count; i++) {
                if (accounts[i].accountNumber == accNo) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) withdraw(&accounts[idx]);
            else printf("Account not found.\n");
        } else if (choice == 4) {
            int accNo, idx = -1;
            printf("Enter Account Number: ");
            scanf("%d", &accNo);
            for (int i = 0; i < count; i++) {
                if (accounts[i].accountNumber == accNo) {
                    idx = i;
                    break;
                }
            }
            if (idx != -1) displayAccount(accounts[idx]);
            else printf("Account not found.\n");
        } else if (choice == 5) {
            printf("Exiting...\n");
        } else {
            printf("Invalid choice.\n");
        }
    } while (choice != 5);
    return 0;
}
