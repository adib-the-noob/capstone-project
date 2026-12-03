#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "circulation.h"
#include "store.h"
#include "utils.h"
#include "audit.h"

int hasOverdueBooks(const char *userId) {
    char today[16];
    getTodayDate(today);
    long todayDays = dateToTotalDays(today);

    for (int i = 0; i < borrowCount; i++) {
        if (!borrowLogs[i].isReturned && equalsIgnoreCase(borrowLogs[i].userId, userId)) {
            long dueDays = dateToTotalDays(borrowLogs[i].dueDate);
            if (dueDays != -1 && todayDays > dueDays) {
                return 1;
            }
        }
    }
    return 0;
}

int nextTransactionNumber(void) {
    int maxNum = 0;
    for (int i = 0; i < borrowCount; i++) {
        int n = atoi(borrowLogs[i].transactionId + 3);
        if (n > maxNum) maxNum = n;
    }
    return maxNum + 1;
}

/* Used by the librarian, who acts on behalf of a member. Returns -1 on cancel/invalid. */
int promptMemberIndex(const char *prompt) {
    char userId[16];
    readToken(prompt, userId, sizeof(userId));
    if (strcmp(userId, "0") == 0 || userId[0] == '\0') return -1;
    int idx = findMemberIndex(userId);
    if (idx == -1) printf("\n[ERROR] Invalid Member ID! Member not registered.\n");
    return idx;
}

void requestBookBorrow(int mIdx) {
    printf("\n============================================\n");
    printf("          BOOK BORROWING & CIRCULATION      \n");
    printf("============================================\n");

    if (borrowCount >= MAX_BORROWS) {
        printf("\n[ERROR] Borrowing transaction log capacity reached!\n");
        return;
    }
    Member *m = &memberList[mIdx];

    if (!m->isActive) {
        printf("\n[ERROR] Member account is inactive!\n");
        return;
    }
    if (m->activeBorrowCount >= roleLimit(m)) {
        printf("\n[DENIED] Borrowing limit reached! Maximum %d books allowed for a %s.\n",
               roleLimit(m), m->role);
        return;
    }
    if (m->pendingFine > 0.0) {
        printf("\n[DENIED] Member has unpaid fine of %.2f BDT! Clear fines before borrowing.\n", m->pendingFine);
        return;
    }
    if (hasOverdueBooks(m->userId)) {
        printf("\n[DENIED] Member currently holds overdue book(s)! Return overdue items first.\n");
        return;
    }

    char bookId[16];
    readToken("Enter Book ID to Borrow (e.g. BK101) (or '0' to Cancel): ", bookId, sizeof(bookId));
    if (strcmp(bookId, "0") == 0 || bookId[0] == '\0') return;

    int bIdx = findBookIndex(bookId);
    if (bIdx == -1) {
        printf("\n[ERROR] Book ID not found in catalog!\n");
        return;
    }

    for (int i = 0; i < borrowCount; i++) {
        if (!borrowLogs[i].isReturned &&
            equalsIgnoreCase(borrowLogs[i].userId, m->userId) &&
            equalsIgnoreCase(borrowLogs[i].bookId, bookCatalog[bIdx].bookId)) {
            printf("\n[DENIED] Member already has an active loan for this book!\n");
            return;
        }
    }

    if (bookCatalog[bIdx].availableCopies <= 0) {
        printf("\n[ERROR] Stock exhausted! '%s' is currently Issued (0 copies available).\n",
               bookCatalog[bIdx].title);
        return;
    }

    bookCatalog[bIdx].availableCopies--;
    updateBookStatus(bIdx);
    m->activeBorrowCount++;

    BorrowRecord rec;
    memset(&rec, 0, sizeof(rec));
    snprintf(rec.transactionId, sizeof(rec.transactionId), "TXN%03d", nextTransactionNumber());
    strcpy(rec.bookId, bookCatalog[bIdx].bookId);
    strcpy(rec.bookTitle, bookCatalog[bIdx].title);
    strcpy(rec.userId, m->userId);
    strcpy(rec.userName, m->fullName);
    getTodayDate(rec.issueDate);
    addDaysToDate(rec.issueDate, roleLoanDays(m), rec.dueDate);
    strcpy(rec.returnDate, "Pending");
    rec.fineAmount = 0.0;
    rec.isReturned = 0;
    rec.renewCount = 0;

    borrowLogs[borrowCount++] = rec;
    saveAllBinaryData();
    appendAuditLog("BORROW", rec.userId, rec.bookId, 0.0);

    printf("\n--------------------------------------------\n");
    printf("[SUCCESS] Book successfully issued!\n");
    printf("  Transaction ID : %s\n", rec.transactionId);
    printf("  Member         : %s (%s)\n", rec.userName, rec.userId);
    printf("  Book           : %s (%s)\n", rec.bookTitle, rec.bookId);
    printf("  Issue Date     : %s\n", rec.issueDate);
    printf("  Scheduled Due  : %s (%d Days)\n", rec.dueDate, roleLoanDays(m));
    printf("--------------------------------------------\n");
}

void renewLoan(int mIdx) {
    printf("\n============================================\n");
    printf("               LOAN RENEWAL                 \n");
    printf("============================================\n");

    Member *m = &memberList[mIdx];
    char bookId[16];
    readToken("Enter Book ID to Renew (or '0' to Cancel): ", bookId, sizeof(bookId));
    if (strcmp(bookId, "0") == 0 || bookId[0] == '\0') return;

    int logIdx = -1;
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowLogs[i].isReturned &&
            equalsIgnoreCase(borrowLogs[i].userId, m->userId) &&
            equalsIgnoreCase(borrowLogs[i].bookId, bookId)) {
            logIdx = i;
            break;
        }
    }
    if (logIdx == -1) {
        printf("\n[ERROR] No active loan found for Member '%s' and Book '%s'!\n", m->userId, bookId);
        return;
    }

    BorrowRecord *rec = &borrowLogs[logIdx];
    char today[16];
    getTodayDate(today);
    long todayDays = dateToTotalDays(today);
    long dueDays = dateToTotalDays(rec->dueDate);

    if (!m->isActive) {
        printf("\n[DENIED] Member account is inactive!\n");
    } else if (rec->renewCount >= MAX_RENEWALS) {
        printf("\n[DENIED] This loan has already been renewed the maximum %d time(s).\n", MAX_RENEWALS);
    } else if (dueDays != -1 && todayDays > dueDays) {
        printf("\n[DENIED] Loan is overdue (due %s). Return the book instead.\n", rec->dueDate);
    } else if (m->pendingFine > 0.0) {
        printf("\n[DENIED] Member has unpaid fine of %.2f BDT! Clear fines before renewing.\n", m->pendingFine);
    } else {
        char newDue[16];
        addDaysToDate(rec->dueDate, roleLoanDays(m), newDue);
        printf("\n[SUCCESS] Loan renewed!\n");
        printf("  Transaction ID : %s\n", rec->transactionId);
        printf("  Book           : %s (%s)\n", rec->bookTitle, rec->bookId);
        printf("  Old Due Date   : %s\n", rec->dueDate);
        printf("  New Due Date   : %s\n", newDue);
        strcpy(rec->dueDate, newDue);
        rec->renewCount++;
        saveAllBinaryData();
        appendAuditLog("RENEW", rec->userId, rec->bookId, 0.0);
    }
}

void processBookReturn(int mIdx) {
    printf("\n============================================\n");
    printf("       BOOK RETURN & OVERDUE PENALTY        \n");
    printf("============================================\n");

    Member *m = &memberList[mIdx];
    char bookId[16];
    readToken("Enter Returning Book ID (or '0' to Cancel): ", bookId, sizeof(bookId));
    if (strcmp(bookId, "0") == 0 || bookId[0] == '\0') return;

    int logIdx = -1;
    for (int i = 0; i < borrowCount; i++) {
        if (!borrowLogs[i].isReturned &&
            equalsIgnoreCase(borrowLogs[i].userId, m->userId) &&
            equalsIgnoreCase(borrowLogs[i].bookId, bookId)) {
            logIdx = i;
            break;
        }
    }

    if (logIdx == -1) {
        printf("\n[ERROR] No active borrowing record found for Member '%s' and Book '%s'!\n",
               m->userId, bookId);
        return;
    }

    char retDate[16];
    getTodayDate(retDate);
    printf("Scheduled Due Date : %s\n", borrowLogs[logIdx].dueDate);
    int dateOpt;
    char prompt[160];
    snprintf(prompt, sizeof(prompt),
             "Default Return Date: %s (Press '1' to use today, or '2' to enter custom DD-MM-YYYY): ", retDate);
    if (readInt(prompt, &dateOpt) && dateOpt == 2) {
        readToken("Enter Return Date (DD-MM-YYYY): ", retDate, sizeof(retDate));
    }

    long dueDays = dateToTotalDays(borrowLogs[logIdx].dueDate);
    long retDays = dateToTotalDays(retDate);
    long issueDays = dateToTotalDays(borrowLogs[logIdx].issueDate);
    if (retDays == -1) {
        printf("\n[ERROR] Invalid date format! Use DD-MM-YYYY.\n");
        return;
    }
    if (issueDays != -1 && retDays < issueDays) {
        printf("\n[ERROR] Return date cannot be earlier than the issue date (%s)!\n",
               borrowLogs[logIdx].issueDate);
        return;
    }

    long overdueDays = 0;
    double fine = 0.0;
    if (dueDays != -1 && retDays > dueDays) {
        overdueDays = retDays - dueDays;
        fine = overdueDays * DAILY_FINE_RATE;
    }

    int bIdx = findBookIndex(borrowLogs[logIdx].bookId);
    if (bIdx != -1) {
        if (bookCatalog[bIdx].availableCopies < bookCatalog[bIdx].totalStock) {
            bookCatalog[bIdx].availableCopies++;
        }
        updateBookStatus(bIdx);
    }

    if (m->activeBorrowCount > 0) m->activeBorrowCount--;
    m->pendingFine += fine;

    strcpy(borrowLogs[logIdx].returnDate, retDate);
    borrowLogs[logIdx].fineAmount = fine;
    borrowLogs[logIdx].isReturned = 1;

    saveAllBinaryData();
    appendAuditLog("RETURN", borrowLogs[logIdx].userId, borrowLogs[logIdx].bookId, fine);

    printf("\n============================================\n");
    printf("             BOOK RETURN SUMMARY            \n");
    printf("============================================\n");
    printf(" Transaction ID : %s\n", borrowLogs[logIdx].transactionId);
    printf(" Book Returned  : %s (%s)\n", borrowLogs[logIdx].bookTitle, borrowLogs[logIdx].bookId);
    printf(" Member         : %s (%s)\n", borrowLogs[logIdx].userName, borrowLogs[logIdx].userId);
    printf(" Due Date       : %s\n", borrowLogs[logIdx].dueDate);
    printf(" Return Date    : %s\n", borrowLogs[logIdx].returnDate);
    printf(" Overdue Days   : %ld day(s)\n", overdueDays);
    printf(" Assessed Fine  : %.2f BDT (Rate: %.2f BDT/day)\n", fine, DAILY_FINE_RATE);
    printf("============================================\n");
    if (fine > 0.0) {
        printf("[NOTICE] Overdue penalty of %.2f BDT logged to member profile.\n", fine);
    } else {
        printf("[SUCCESS] Book returned on time with 0.00 BDT penalty.\n");
    }
}

void viewMemberCirculationHistory(int mIdx) {
    Member *m = &memberList[mIdx];
    printf("\n============================================\n");
    printf("         MEMBER PROFILE & LOAN HISTORY      \n");
    printf("============================================\n");
    printf(" Member ID     : %s | Role: %s\n", m->userId, m->role);
    printf(" Full Name     : %s | Dept: %s\n", m->fullName, m->department);
    printf(" Active Loans  : %d / %d | Pending Fine: %.2f BDT\n",
           m->activeBorrowCount, roleLimit(m), m->pendingFine);
    printf("---------------------------------------------------------------------\n");
    printf(" %-8s %-8s %-24s %-12s %-12s %-10s %s\n",
           "TXN ID", "BOOK ID", "TITLE", "ISSUE DATE", "DUE DATE", "FINE", "STATUS");
    printf("---------------------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (equalsIgnoreCase(borrowLogs[i].userId, m->userId)) {
            found = 1;
            printf(" %-8s %-8s %-24.24s %-12s %-12s %-10.2f %s\n",
                   borrowLogs[i].transactionId, borrowLogs[i].bookId, borrowLogs[i].bookTitle,
                   borrowLogs[i].issueDate, borrowLogs[i].dueDate, borrowLogs[i].fineAmount,
                   borrowLogs[i].isReturned ? "Returned" : "Active");
        }
    }
    if (!found) {
        printf(" [INFO] No borrowing records found for this member.\n");
    }
    printf("---------------------------------------------------------------------\n");
}
