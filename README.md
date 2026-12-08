# Bank Transaction Management System

## About the Project
This is a simple Bank Transaction Management System developed using C language. It manages basic banking operations using three important data structures: Stack, Queue, and Linked List.

## Features
- Deposit Money
- Withdraw Money
- Process Pending Transactions
- Undo Last Transaction
- View Transaction History
- Check Account Balance

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| Stack | Undo last transaction (LIFO) |
| Queue | Manage pending transactions (FIFO) |
| Linked List | Store transaction history |

## Technologies Used
- Programming Language: C
- Header Files: stdio.h, stdlib.h, string.h
- Concepts: Structures, Pointers, Dynamic Memory Allocation

## How to Run

**Step 1:** Save the program as `bank.c`.

**Step 2:** Compile the program:

```bash
gcc bank.c -o bank
```

**Step 3:** Run the program:

```bash
./bank
```

For Windows:

```bash
bank.exe
```

## Menu Options

1. Deposit
2. Withdraw
3. Process Transactions
4. Undo Transaction
5. Transaction History
6. Check Balance
7. Exit

## Working
- New transactions are stored in a Queue.
- Completed transactions are stored in a Stack.
- Transaction records are maintained using a Linked List.
- The Stack allows users to reverse their last completed transaction.

## Conclusion
This project demonstrates the practical implementation of Stack, Queue, and Linked List in C programming. It helps understand how data structures can be used in a real-world banking application.

**Project Type:** Data Structures and Algorithms (DSA)  
**Language:** C
