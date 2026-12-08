#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50

/* Transaction types */
#define DEPOSIT 1
#define WITHDRAW 2

/* ================= ACCOUNT ================= */

typedef struct {
    int accountNumber;
    char name[NAME_SIZE];
    double balance;
} Account;

/* ================= TRANSACTION ================= */

typedef struct {
    int type;
    double amount;
    int transactionId;
} Transaction;

/* ================= STACK ================= */
/* Stack stores completed transactions for undo */

typedef struct StackNode {
    Transaction data;
    struct StackNode *next;
} StackNode;

StackNode *top = NULL;

/* ================= QUEUE ================= */
/* Queue stores pending transactions */

typedef struct QueueNode {
    Transaction data;
    struct QueueNode *next;
} QueueNode;

QueueNode *front = NULL;
QueueNode *rear = NULL;

/* ================= LINKED LIST ================= */
/* Linked list stores transaction history */

typedef struct HistoryNode {
    int transactionId;
    char type[20];
    double amount;
    double balanceAfter;
    struct HistoryNode *next;
} HistoryNode;

HistoryNode *historyHead = NULL;
HistoryNode *historyTail = NULL;

int nextTransactionId = 1;

/* ================= INPUT FUNCTIONS ================= */

void clearInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Clear remaining input */
    }
}

int readInt(const char *message) {
    int value;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%d", &value);

        if (result == 1) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid input. Enter an integer.\n");
        clearInputBuffer();
    }
}

double readAmount(const char *message) {
    double amount;
    int result;

    while (1) {
        printf("%s", message);
        result = scanf("%lf", &amount);

        if (result == 1) {
            clearInputBuffer();

            if (amount > 0) {
                return amount;
            }
        } else {
            clearInputBuffer();
        }

        printf("Enter a valid amount greater than zero.\n");
    }
}

/* ================= STACK FUNCTIONS ================= */

void push(Transaction transaction) {
    StackNode *newNode =
        (StackNode *)malloc(sizeof(StackNode));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    newNode->data = transaction;
    newNode->next = top;
    top = newNode;
}

int pop(Transaction *transaction) {
    StackNode *temp;

    if (top == NULL) {
        return 0;
    }

    temp = top;
    *transaction = temp->data;

    top = top->next;

    free(temp);

    return 1;
}

void displayStack(void) {
    StackNode *temp = top;

    printf("\n--- UNDO STACK (TOP TO BOTTOM) ---\n");

    if (temp == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    while (temp != NULL) {
        printf("Transaction ID: %d | Amount: %.2f\n",
               temp->data.transactionId,
               temp->data.amount);

        temp = temp->next;
    }
}

/* ================= QUEUE FUNCTIONS ================= */

void enqueue(Transaction transaction) {
    QueueNode *newNode =
        (QueueNode *)malloc(sizeof(QueueNode));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    newNode->data = transaction;
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

int dequeue(Transaction *transaction) {
    QueueNode *temp;

    if (front == NULL) {
        return 0;
    }

    temp = front;
    *transaction = temp->data;

    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    free(temp);

    return 1;
}

void displayQueue(void) {
    QueueNode *temp = front;

    printf("\n--- PENDING TRANSACTION QUEUE ---\n");

    if (temp == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    while (temp != NULL) {
        printf("ID: %d | Type: %s | Amount: %.2f\n",
               temp->data.transactionId,
               temp->data.type == DEPOSIT
                   ? "Deposit" : "Withdrawal",
               temp->data.amount);

        temp = temp->next;
    }
}

/* ================= HISTORY FUNCTIONS ================= */

void addHistory(int id, const char *type,
                double amount, double balance) {
    HistoryNode *newNode =
        (HistoryNode *)malloc(sizeof(HistoryNode));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    newNode->transactionId = id;

    strncpy(newNode->type, type, sizeof(newNode->type) - 1);
    newNode->type[sizeof(newNode->type) - 1] = '\0';

    newNode->amount = amount;
    newNode->balanceAfter = balance;
    newNode->next = NULL;

    if (historyHead == NULL) {
        historyHead = historyTail = newNode;
    } else {
        historyTail->next = newNode;
        historyTail = newNode;
    }
}

void displayHistory(void) {
    HistoryNode *temp = historyHead;

    printf("\n========== TRANSACTION HISTORY ==========\n");

    if (temp == NULL) {
        printf("No transaction history available.\n");
        return;
    }

    printf("%-8s %-15s %-12s %-15s\n",
           "ID", "Type", "Amount", "Balance");

    while (temp != NULL) {
        printf("%-8d %-15s %-12.2f %-15.2f\n",
               temp->transactionId,
               temp->type,
               temp->amount,
               temp->balanceAfter);

        temp = temp->next;
    }
}

/* ================= BANK FUNCTIONS ================= */

void displayAccount(Account account) {
    printf("\n========== ACCOUNT DETAILS ==========\n");
    printf("Account Number : %d\n", account.accountNumber);
    printf("Account Holder : %s\n", account.name);
    printf("Current Balance: %.2f\n", account.balance);
}

void requestTransaction(int type) {
    Transaction transaction;

    transaction.type = type;
    transaction.amount = readAmount("Enter amount: ");
    transaction.transactionId = nextTransactionId++;

    enqueue(transaction);

    printf("\nTransaction request added successfully.\n");
    printf("Transaction ID: %d\n", transaction.transactionId);
}

void processQueue(Account *account) {
    Transaction transaction;
    int processed = 0;

    printf("\n========== PROCESSING QUEUE ==========\n");

    if (front == NULL) {
        printf("No pending transactions.\n");
        return;
    }

    while (dequeue(&transaction)) {

        printf("\nProcessing Transaction ID: %d\n",
               transaction.transactionId);

        if (transaction.type == DEPOSIT) {

            account->balance += transaction.amount;

            push(transaction);

            addHistory(transaction.transactionId,
                       "Deposit",
                       transaction.amount,
                       account->balance);

            printf("Deposit successful.\n");

        } else if (transaction.type == WITHDRAW) {

            if (account->balance >= transaction.amount) {

                account->balance -= transaction.amount;

                push(transaction);

                addHistory(transaction.transactionId,
                           "Withdrawal",
                           transaction.amount,
                           account->balance);

                printf("Withdrawal successful.\n");

            } else {

                printf("Transaction failed: "
                       "Insufficient balance.\n");

                addHistory(transaction.transactionId,
                           "Failed",
                           transaction.amount,
                           account->balance);
            }
        }

        processed++;
    }

    printf("\nProcessed %d transaction request(s).\n", processed);
    printf("Available Balance: %.2f\n", account->balance);
}

void undoTransaction(Account *account) {
    Transaction transaction;

    if (!pop(&transaction)) {
        printf("\nNo transaction available to undo.\n");
        return;
    }

    if (transaction.type == DEPOSIT) {

        account->balance -= transaction.amount;

        addHistory(transaction.transactionId,
                   "Undo Deposit",
                   transaction.amount,
                   account->balance);

        printf("\nLast deposit has been reversed.\n");

    } else if (transaction.type == WITHDRAW) {

        account->balance += transaction.amount;

        addHistory(transaction.transactionId,
                   "Undo Withdrawal",
                   transaction.amount,
                   account->balance);

        printf("\nLast withdrawal has been reversed.\n");
    }

    printf("Updated Balance: %.2f\n", account->balance);
}

/* ================= MEMORY CLEANUP ================= */

void freeMemory(void) {
    StackNode *stackTemp;
    QueueNode *queueTemp;
    HistoryNode *historyTemp;

    while (top != NULL) {
        stackTemp = top;
        top = top->next;
        free(stackTemp);
    }

    while (front != NULL) {
        queueTemp = front;
        front = front->next;
        free(queueTemp);
    }

    rear = NULL;

    while (historyHead != NULL) {
        historyTemp = historyHead;
        historyHead = historyHead->next;
        free(historyTemp);
    }

    historyTail = NULL;
}

/* ================= MAIN FUNCTION ================= */

int main(void) {
    Account account;
    int choice;

    printf("========================================\n");
    printf("     BANK TRANSACTION MANAGEMENT\n");
    printf("========================================\n");

    account.accountNumber = readInt("Enter Account Number: ");

    printf("Enter Account Holder Name: ");

    if (fgets(account.name, sizeof(account.name), stdin) == NULL) {
        printf("Invalid name.\n");
        return 1;
    }

    account.name[strcspn(account.name, "\n")] = '\0';

    account.balance = readAmount("Enter Opening Balance: ");

    do {
        printf("\n\n========== MAIN MENU ==========\n");
        printf("1. View Account Details\n");
        printf("2. Request Deposit\n");
        printf("3. Request Withdrawal\n");
        printf("4. Process Pending Transactions\n");
        printf("5. Undo Last Transaction\n");
        printf("6. View Transaction History\n");
        printf("7. View Pending Queue\n");
        printf("8. View Undo Stack\n");
        printf("9. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:
                displayAccount(account);
                break;

            case 2:
                requestTransaction(DEPOSIT);
                break;

            case 3:
                requestTransaction(WITHDRAW);
                break;

            case 4:
                processQueue(&account);
                break;

            case 5:
                undoTransaction(&account);
                break;

            case 6:
                displayHistory();
                break;

            case 7:
                displayQueue();
                break;

            case 8:
                displayStack();
                break;

            case 9:
                printf("\nThank you for using the system.\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 9);

    freeMemory();

    return 0;
}
