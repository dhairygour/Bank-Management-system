
#include <stdio.h>
#include <stdlib.h>

#define D 1
#define W 2

typedef struct {
    int id, type;
    float amount;
} Transaction;

typedef struct Node {
    Transaction t;
    float balance;
    char status[25];
    struct Node *next;
} Node;

Node *top = NULL, *front = NULL, *rear = NULL, *head = NULL;
int id = 1;

/* Stack */
void push(Transaction t) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) exit(1);

    n->t = t;
    n->next = top;
    top = n;
}

int pop(Transaction *t) {
    if (!top) return 0;

    Node *p = top;
    *t = p->t;
    top = top->next;
    free(p);
    return 1;
}

/* Queue */
void enqueue(Transaction t) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) exit(1);

    n->t = t;
    n->next = NULL;

    if (!rear)
        front = rear = n;
    else {
        rear->next = n;
        rear = n;
    }
}

int dequeue(Transaction *t) {
    if (!front) return 0;

    Node *p = front;
    *t = p->t;
    front = front->next;

    if (!front) rear = NULL;

    free(p);
    return 1;
}

/* Transaction History */
void history(Transaction t, float b, const char *status) {
   Node *n = (Node*)malloc(sizeof(Node));
    if (!n) exit(1);

    n->t = t;
    n->balance = b;
    snprintf(n->status, sizeof(n->status), "%s", status);
    n->next = NULL;

    if (!head)
        head = n;
    else {
        Node *p = head;
        while (p->next)
            p = p->next;
        p->next = n;
    }
}

/* Process Transactions */
void process(float *b) {
    Transaction t;

    if (!front) {
        printf("No Pending Transactions!\n");
        return;
    }

    while (dequeue(&t)) {
        if (t.type == D) {
            *b += t.amount;
            push(t);
            history(t, *b, "Deposit");
            printf("Deposit Successful!\n");
        }
        else if (*b >= t.amount) {
            *b -= t.amount;
            push(t);
            history(t, *b, "Withdrawal");
            printf("Withdrawal Successful!\n");
        }
        else {
            printf("Insufficient Balance!\n");
            history(t, *b, "Failed");
        }
    }

    printf("Available Balance: %.2f\n", *b);
}

/* Undo Transaction */
void undo(float *b) {
    Transaction t;

    if (!pop(&t)) {
        printf("Nothing to Undo!\n");
        return;
    }

    if (t.type == D) {
        *b -= t.amount;
        history(t, *b, "Undo Deposit");
    }
    else {
        *b += t.amount;
        history(t, *b, "Undo Withdrawal");
    }

    printf("Transaction Undone!\n");
    printf("Updated Balance: %.2f\n", *b);
}

/* Display History */
void display(void) {
    Node *p = head;

    printf("\nID\tType\t\tAmount\tBalance\n");

    if (!p) {
        printf("No History Available!\n");
        return;
    }

    while (p) {
        printf("%d\t%-15s %.2f\t%.2f\n",
               p->t.id, p->status,
               p->t.amount, p->balance);
        p = p->next;
    }
}

/* Memory Cleanup */
void cleanup(void) {
    Node *p;

    while (top) {
        p = top;
        top = top->next;
        free(p);
    }

    while (front) {
        p = front;
        front = front->next;
        free(p);
    }

    rear = NULL;

    while (head) {
        p = head;
        head = head->next;
        free(p);
    }
}

/* Main Function */
int main(void) {
    int choice;
    float balance;
    Transaction t;

    printf("Enter Opening Balance: ");

    if (scanf("%f", &balance) != 1 || balance < 0) {
        printf("Invalid Balance!\n");
        return 1;
    }

    do {
        printf("\n===== BANK MANAGEMENT =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Process Transactions\n");
        printf("4. Undo Transaction\n");
        printf("5. Transaction History\n");
        printf("6. Check Balance\n");
        printf("7. Exit\n");

        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input!\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        switch (choice) {
            case 1:
            case 2:
                printf("Enter Amount: ");

                if (scanf("%f", &t.amount) != 1 ||
                    t.amount <= 0) {
                    printf("Invalid Amount!\n");
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    break;
                }

                t.id = id++;
                t.type = (choice == 1) ? D : W;

                enqueue(t);
                printf("Request Added! ID: %d\n", t.id);
                break;

            case 3:
                process(&balance);
                break;

            case 4:
                undo(&balance);
                break;

            case 5:
                display();
                break;

            case 6:
                printf("Current Balance: %.2f\n", balance);
                break;

            case 7:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 7);

    cleanup();
    return 0;
}
