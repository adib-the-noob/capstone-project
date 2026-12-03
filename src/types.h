#ifndef TYPES_H
#define TYPES_H

/* Shared configuration constants and record types. */

#define MAX_BOOKS 200
#define MAX_USERS 150
#define MAX_BORROWS 500

/* Role-specific circulation rules (FR-1.2) */
#define STUDENT_LIMIT 3
#define STUDENT_DAYS 14
#define FACULTY_LIMIT 5
#define FACULTY_DAYS 30
#define MAX_RENEWALS 1
#define DAILY_FINE_RATE 10.0

#define DATA_MAGIC 0x4C4D5332 /* file-format tag; mismatch => regenerate clean file */
#define AUDIT_FILE "audit.log"

typedef struct {
    char bookId[16];
    char title[64];
    char author[48];
    char subject[32];
    int totalStock;
    int availableCopies;
    char status[16];
} Book;

typedef struct {
    char userId[16];
    char pin[16];
    char fullName[50];
    char department[32];
    char role[16];
    int activeBorrowCount;
    double pendingFine;
    int isActive;
} Member;

typedef struct {
    char transactionId[16];
    char bookId[16];
    char bookTitle[64];
    char userId[16];
    char userName[50];
    char issueDate[16];
    char dueDate[16];
    char returnDate[16];
    double fineAmount;
    int isReturned;
    int renewCount;
} BorrowRecord;

#endif
