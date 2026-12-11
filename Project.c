/*
 * Project: Bank Database System
 * Implemented by: اياد احمد محمد
 * File: bank_private.h (Private macros & constants)
 */

#ifndef BANK_PRIVATE_H
#define BANK_PRIVATE_H
#define MAX_ACCOUNTS 100
#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "1234"
#define NAME_LEN 100
#define ADDR_LEN 100
#define NID_LEN 20
#define PASS_LEN 20
#define STATUS_LEN 15
#define INITIAL_ID 1001
#endif 
#ifndef BANK_CONFIG_H
#define BANK_CONFIG_H

#define DEFAULT_BALANCE 0.0f
#define MIN_NAME_WORDS 3
#define NATIONAL_ID_DIGITS 14

#endif
/*
 * Project: Bank Database System
 * Implemented by: اياد احمد محمد
 * File: bank.h (Struct & function prototypes)
 */

#ifndef BANK_H
#define BANK_H

#include "bank_private.h"
#include "bank_config.h"

typedef struct {
    int accountId;
    char fullName[NAME_LEN];
    char address[ADDR_LEN];
    int age;
    char nationalId[NID_LEN];
    float balance;
    char status[STATUS_LEN]; /* Active, Restricted, Closed */
    char password[PASS_LEN];
} Account;

void initSystem(Account accounts[], int *count);
void adminWindow(Account accounts[], int *count);
void clientWindow(Account accounts[], int count);

void createNewAccount(Account accounts[], int *count);
void openExistingAccount(Account accounts[], int count);
void openAccountSubMenu(Account accounts[], int count, int idx);

void makeTransaction(Account accounts[], int count, int senderIdx);
void changeAccountStatus(Account *acc);
void getCash(Account *acc);
void depositInAccount(Account *acc);
void changeAccountPassword(Account *acc);

int findAccountIndexById(Account accounts[], int count, int id);
void generateRandomPassword(char *passOut, int seedOffset);
int isValidThreeNames(const char *name);
int isValidNationalId(const char *nid);

#endif
/*
 * Project: Bank Database System
 * Implemented by: اياد احمد محمد
 * File: bank.c (Functions implementation)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bank.h"

void initSystem(Account accounts[], int *count) {
    *count = 0;
    srand((unsigned int)time(NULL));
}

int isValidThreeNames(const char *name) {
    int words = 0;
    int inWord = 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (name[i] != ' ' && name[i] != '\n' && name[i] != '\r' && name[i] != '\t') {
            if (!inWord) {
                words++;
                inWord = 1;
            }
        } else {
            inWord = 0;
        }
    }
    return words >= MIN_NAME_WORDS;
}

int isValidNationalId(const char *nid) {
    if ((int)strlen(nid) != NATIONAL_ID_DIGITS) {
        return 0;
    }
    for (int i = 0; i < NATIONAL_ID_DIGITS; i++) {
        if (nid[i] < '0' || nid[i] > '9') {
            return 0;
        }
    }
    return 1;
}

void generateRandomPassword(char *passOut, int seedOffset) {
    const char charset[] = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghjkmnpqrstuvwxyz23456789";
    int charsetSize = (int)(sizeof(charset) - 1);
    int len = 8;

    for (int i = 0; i < len; i++) {
        int r = (rand() + seedOffset + i * 7) % charsetSize;
        passOut[i] = charset[r];
    }
    passOut[len] = '\0';
}

int findAccountIndexById(Account accounts[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountId == id) {
            return i;
        }
    }
    return -1;
}

void createNewAccount(Account accounts[], int *count) {
    if (*count >= MAX_ACCOUNTS) {
        printf("Bank storage is full!\n");
        return;
    }

    Account acc;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    printf("\n--- Create New Account ---\n");
    printf("Enter Full Name (at least 3 names): ");
    fgets(acc.fullName, NAME_LEN, stdin);
    acc.fullName[strcspn(acc.fullName, "\n")] = '\0';

    if (!isValidThreeNames(acc.fullName)) {
        printf("Error: Please enter at least three names.\n");
        return;
    }

    printf("Enter Full Address: ");
    fgets(acc.address, ADDR_LEN, stdin);
    acc.address[strcspn(acc.address, "\n")] = '\0';

    printf("Enter Age: ");
    scanf("%d", &acc.age);

    printf("Enter National ID (14 digits): ");
    scanf("%19s", acc.nationalId);
    if (!isValidNationalId(acc.nationalId)) {
        printf("Error: National ID must be 14 digits.\n");
        return;
    }

    acc.accountId = INITIAL_ID + (*count);
    acc.balance = DEFAULT_BALANCE;
    strcpy(acc.status, "Active");
    generateRandomPassword(acc.password, *count);

    accounts[*count] = acc;
    (*count)++;

    printf("\nAccount created successfully!\n");
    printf("Bank Account ID : %d\n", acc.accountId);
    printf("Generated Pass  : %s\n", acc.password);
    printf("Account Status  : %s\n", acc.status);
    printf("Initial Balance : %.2f\n", acc.balance);
}

void makeTransaction(Account accounts[], int count, int senderIdx) {
    if (strcmp(accounts[senderIdx].status, "Active") != 0) {
        printf("Action denied: Account is %s.\n", accounts[senderIdx].status);
        return;
    }

    int targetId;
    float amount;
    printf("Enter target Bank Account ID: ");
    scanf("%d", &targetId);

    int targetIdx = findAccountIndexById(accounts, count, targetId);
    if (targetIdx == -1) {
        printf("Target account not found!\n");
        return;
    }

    if (targetIdx == senderIdx) {
        printf("Cannot transfer to the same account!\n");
        return;
    }

    if (strcmp(accounts[targetIdx].status, "Active") != 0) {
        printf("Transaction failed: Target account is %s.\n", accounts[targetIdx].status);
        return;
    }

    printf("Enter amount to transfer: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount >= accounts[senderIdx].balance) {
        printf("Transaction failed: Amount must be positive and less than current balance (%.2f).\n",
               accounts[senderIdx].balance);
        return;
    }

    accounts[senderIdx].balance -= amount;
    accounts[targetIdx].balance += amount;
    printf("Transaction successful! New balance: %.2f\n", accounts[senderIdx].balance);
}

void changeAccountStatus(Account *acc) {
    int choice;
    printf("\nChange Account Status:\n");
    printf("1. Active\n");
    printf("2. Restricted\n");
    printf("3. Closed\n");
    printf("Choose option: ");
    scanf("%d", &choice);

    if (choice == 1) {
        strcpy(acc->status, "Active");
    } else if (choice == 2) {
        strcpy(acc->status, "Restricted");
    } else if (choice == 3) {
        strcpy(acc->status, "Closed");
    } else {
        printf("Invalid choice.\n");
        return;
    }
    printf("Status updated to: %s\n", acc->status);
}

void getCash(Account *acc) {
    if (strcmp(acc->status, "Active") != 0) {
        printf("Action denied: Account is %s.\n", acc->status);
        return;
    }

    float amount;
    printf("Enter cash amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount >= acc->balance) {
        printf("Withdrawal failed: Amount must be positive and less than balance (%.2f).\n", acc->balance);
        return;
    }

    acc->balance -= amount;
    printf("Cash withdrawn! Remaining balance: %.2f\n", acc->balance);
}

void depositInAccount(Account *acc) {
    if (strcmp(acc->status, "Active") != 0) {
        printf("Action denied: Account is %s.\n", acc->status);
        return;
    }

    float amount;
    printf("Enter cash amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Deposit failed: Amount must be greater than zero.\n");
        return;
    }

    acc->balance += amount;
    printf("Deposit successful! New balance: %.2f\n", acc->balance);
}

void changeAccountPassword(Account *acc) {
    if (strcmp(acc->status, "Active") != 0) {
        printf("Action denied: Account is %s.\n", acc->status);
        return;
    }

    char oldPass[PASS_LEN], newPass[PASS_LEN];
    printf("Enter old password: ");
    scanf("%19s", oldPass);

    if (strcmp(oldPass, acc->password) != 0) {
        printf("Wrong old password!\n");
        return;
    }

    printf("Enter new password: ");
    scanf("%19s", newPass);
    strcpy(acc->password, newPass);
    printf("Password changed successfully!\n");
}

void openAccountSubMenu(Account accounts[], int count, int idx) {
    int choice = 0;
    while (choice != 5) {
        printf("\n--- Account #%d (%s | Status: %s | Balance: %.2f) ---\n",
               accounts[idx].accountId, accounts[idx].fullName,
               accounts[idx].status, accounts[idx].balance);
        printf("1. Make Transaction\n");
        printf("2. Change Account Status\n");
        printf("3. Get Cash\n");
        printf("4. Deposit in Account\n");
        printf("5. Return to Main Menu\n");
        printf("Press choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                makeTransaction(accounts, count, idx);
                break;
            case 2:
                changeAccountStatus(&accounts[idx]);
                break;
            case 3:
                getCash(&accounts[idx]);
                break;
            case 4:
                depositInAccount(&accounts[idx]);
                break;
            case 5:
                printf("Returning to Admin Menu...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void openExistingAccount(Account accounts[], int count) {
    int id;
    printf("Enter Client Bank Account ID: ");
    scanf("%d", &id);

    int idx = findAccountIndexById(accounts, count, id);
    if (idx == -1) {
        printf("Account not found!\n");
        return;
    }

    openAccountSubMenu(accounts, count, idx);
}

void adminWindow(Account accounts[], int *count) {
    char user[30], pass[30];
    printf("\n--- Admin Login ---\n");
    printf("Username: ");
    scanf("%29s", user);
    printf("Password: ");
    scanf("%29s", pass);

    if (strcmp(user, ADMIN_USERNAME) != 0 || strcmp(pass, ADMIN_PASSWORD) != 0) {
        printf("Invalid Admin credentials!\n");
        return;
    }

    int choice = 0;
    while (choice != 3) {
        printf("\n=== Admin Window ===\n");
        printf("1. Create New Account\n");
        printf("2. Open Existing Account\n");
        printf("3. Exit System\n");
        printf("Press choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createNewAccount(accounts, count);
                break;
            case 2:
                openExistingAccount(accounts, *count);
                break;
            case 3:
                printf("Exiting system...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}

void clientWindow(Account accounts[], int count) {
    int id;
    char pass[PASS_LEN];

    printf("\n--- Client Login ---\n");
    printf("Enter Bank Account ID: ");
    scanf("%d", &id);
    printf("Enter Password: ");
    scanf("%19s", pass);

    int idx = findAccountIndexById(accounts, count, id);
    if (idx == -1 || strcmp(accounts[idx].password, pass) != 0) {
        printf("Invalid Account ID or Password!\n");
        return;
    }

    if (strcmp(accounts[idx].status, "Active") != 0) {
        printf("Access denied: Account status is %s.\n", accounts[idx].status);
        return;
    }

    int choice = 0;
    while (choice != 5) {
        printf("\n=== Client Window (ID: %d | Balance: %.2f) ===\n",
               accounts[idx].accountId, accounts[idx].balance);
        printf("1. Make Transaction\n");
        printf("2. Change Account Password\n");
        printf("3. Get Cash\n");
        printf("4. Deposit in Account\n");
        printf("5. Return to Main Menu\n");
        printf("Press choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                makeTransaction(accounts, count, idx);
                break;
            case 2:
                changeAccountPassword(&accounts[idx]);
                break;
            case 3:
                getCash(&accounts[idx]);
                break;
            case 4:
                depositInAccount(&accounts[idx]);
                break;
            case 5:
                printf("Returning to Main Menu...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}
#include <stdio.h>
#include "bank.h"

int main(void) {
    Account accounts[MAX_ACCOUNTS];
    int accountCount = 0;
    int mode = 0;

    initSystem(accounts, &accountCount);

    while (1) {
        printf("\n==============================\n");
        printf("     BANK DATABASE SYSTEM     \n");
        printf("==============================\n");
        printf("1. Admin Window\n");
        printf("2. Client Window\n");
        printf("Press 1 or 2: ");
        scanf("%d", &mode);

        if (mode == 1) {
            adminWindow(accounts, &accountCount);
        } else if (mode == 2) {
            clientWindow(accounts, accountCount);
        } else {
            printf("Invalid selection. Please press 1 or 2.\n");
        }
    }

    return 0;
}