#include <stdio.h>
#include <string.h>
#include "admin.h"
#include "auth.h"
#include "audit.h"
#include "catalog.h"
#include "circulation.h"
#include "store.h"
#include "utils.h"

void adminManageBooks(void) {
    while (1) {
        printf("\n============================================\n");
        printf("     ADMIN: BOOK INVENTORY & CATALOGING     \n");
        printf("============================================\n");
        displayAllBooks();
        printf("1. Add New Book to Catalog\n");
        printf("2. Update Book Metadata & Total Stock\n");
        printf("3. Delete Book from Catalog\n");
        printf("0. Back to Librarian Dashboard\n");

        int choice;
        if (!readInt("Enter Choice (0-3): ", &choice)) {
            printf("\n[ERROR] Invalid input!\n");
            continue;
        }

        if (choice == 0) break;
        else if (choice == 1) {
            if (bookCount >= MAX_BOOKS) {
                printf("\n[ERROR] Library catalog capacity is full!\n");
                continue;
            }
            Book nb;
            memset(&nb, 0, sizeof(nb));
            readToken("Enter Unique Book ID (e.g. BK107) (or '0' to Cancel): ", nb.bookId, sizeof(nb.bookId));
            if (strcmp(nb.bookId, "0") == 0) continue;
            if (!isValidId(nb.bookId)) {
                printf("\n[ERROR] Book ID must be 3-15 letters/digits only!\n");
                continue;
            }
            if (findBookIndex(nb.bookId) != -1) {
                printf("\n[ERROR] Book ID '%s' already exists!\n", nb.bookId);
                continue;
            }

            readText("Enter Book Title: ", nb.title, sizeof(nb.title));
            readText("Enter Author Name: ", nb.author, sizeof(nb.author));
            readText("Enter Subject Category: ", nb.subject, sizeof(nb.subject));

            if (!readInt("Enter Total Stock Quantity: ", &nb.totalStock) || nb.totalStock < 1) {
                printf("\n[ERROR] Total stock must be a number of at least 1!\n");
                continue;
            }

            nb.availableCopies = nb.totalStock;
            strcpy(nb.status, "Available");

            bookCatalog[bookCount++] = nb;
            saveAllBinaryData();
            printf("\n[SUCCESS] Book '%s' added to catalog!\n", nb.title);
        }
        else if (choice == 2) {
            char bid[16];
            readToken("Enter Book ID to Update (or '0' to Cancel): ", bid, sizeof(bid));
            if (strcmp(bid, "0") == 0 || bid[0] == '\0') continue;

            int idx = findBookIndex(bid);
            if (idx == -1) {
                printf("\n[ERROR] Book ID not found!\n");
                continue;
            }

            int issuedCount = bookCatalog[idx].totalStock - bookCatalog[idx].availableCopies;
            printf("Updating: %s (Currently Issued: %d, Total Stock: %d)\n",
                   bookCatalog[idx].title, issuedCount, bookCatalog[idx].totalStock);

            char newAuthor[48], newSubject[32];
            readText("Enter Updated Author Name: ", newAuthor, sizeof(newAuthor));
            readText("Enter Updated Subject Category: ", newSubject, sizeof(newSubject));

            char p[80];
            snprintf(p, sizeof(p), "Enter Updated Total Stock (Minimum %d): ", issuedCount);
            int newTotal;
            if (!readInt(p, &newTotal) || newTotal < issuedCount || newTotal < 1) {
                printf("\n[ERROR] New total stock must be a number >= currently issued copies (%d) and >= 1!\n", issuedCount);
                continue;
            }

            strcpy(bookCatalog[idx].author, newAuthor);
            strcpy(bookCatalog[idx].subject, newSubject);
            bookCatalog[idx].totalStock = newTotal;
            bookCatalog[idx].availableCopies = newTotal - issuedCount;
            updateBookStatus(idx);

            saveAllBinaryData();
            printf("\n[SUCCESS] Book metadata and stock updated!\n");
        }
        else if (choice == 3) {
            char bid[16];
            readToken("Enter Book ID to Delete (or '0' to Cancel): ", bid, sizeof(bid));
            if (strcmp(bid, "0") == 0 || bid[0] == '\0') continue;

            int idx = findBookIndex(bid);
            if (idx == -1) {
                printf("\n[ERROR] Book ID not found!\n");
                continue;
            }

            int issuedCount = bookCatalog[idx].totalStock - bookCatalog[idx].availableCopies;
            if (issuedCount > 0) {
                printf("\n[DENIED] Cannot delete book! %d cop(ies) are currently on loan.\n", issuedCount);
                continue;
            }

            for (int i = idx; i < bookCount - 1; i++) {
                bookCatalog[i] = bookCatalog[i + 1];
            }
            bookCount--;
            saveAllBinaryData();
            printf("\n[SUCCESS] Book record removed from catalog!\n");
        }
        else {
            printf("\n[ERROR] Invalid choice!\n");
        }
    }
}

void adminManageMembers(void) {
    while (1) {
        printf("\n=====================================================================================================\n");
        printf("                            ADMIN: REGISTERED PATRONS & MEMBER PROFILES                              \n");
        printf("=====================================================================================================\n");
        printf(" %-10s %-28s %-12s %-10s %-10s %-14s %s\n",
               "USER ID", "FULL NAME", "DEPT", "ROLE", "BORROWED", "PENDING FINE", "STATUS");
        printf("-----------------------------------------------------------------------------------------------------\n");
        for (int i = 0; i < memberCount; i++) {
            printf(" %-10s %-28s %-12s %-10s %-10d %-14.2f %s\n",
                   memberList[i].userId, memberList[i].fullName, memberList[i].department,
                   memberList[i].role, memberList[i].activeBorrowCount,
                   memberList[i].pendingFine, memberList[i].isActive ? "Active" : "Suspended");
        }
        printf("-----------------------------------------------------------------------------------------------------\n");
        printf("1. Register New Student / Faculty Member\n");
        printf("2. Clear Member Overdue Fine\n");
        printf("3. Activate / Suspend Member Account\n");
        printf("0. Back to Librarian Dashboard\n");

        int choice;
        if (!readInt("Enter Choice (0-3): ", &choice)) {
            printf("\n[ERROR] Invalid input!\n");
            continue;
        }

        if (choice == 0) break;
        else if (choice == 1) {
            if (memberCount >= MAX_USERS) {
                printf("\n[ERROR] Member database capacity reached!\n");
                continue;
            }
            Member nm;
            memset(&nm, 0, sizeof(nm));
            readToken("Enter Unique User ID (e.g. STU103 or FAC202) (or '0' to Cancel): ", nm.userId, sizeof(nm.userId));
            if (strcmp(nm.userId, "0") == 0) continue;
            if (!isValidId(nm.userId)) {
                printf("\n[ERROR] User ID must be 3-15 letters/digits only!\n");
                continue;
            }
            if (findMemberIndex(nm.userId) != -1) {
                printf("\n[ERROR] User ID '%s' is already registered!\n", nm.userId);
                continue;
            }

            readToken("Set Login PIN (3-15 letters/digits): ", nm.pin, sizeof(nm.pin));
            if (!isValidId(nm.pin)) {
                printf("\n[ERROR] PIN must be 3-15 letters/digits only!\n");
                continue;
            }

            readText("Enter Full Name: ", nm.fullName, sizeof(nm.fullName));
            readText("Enter Department (e.g. SWE, CSE, EEE): ", nm.department, sizeof(nm.department));

            int rChoice;
            if (!readInt("Select Role (1. Student | 2. Faculty): ", &rChoice) || (rChoice != 1 && rChoice != 2)) {
                printf("\n[ERROR] Role must be 1 (Student) or 2 (Faculty)!\n");
                continue;
            }
            strcpy(nm.role, rChoice == 2 ? "Faculty" : "Student");

            nm.activeBorrowCount = 0;
            nm.pendingFine = 0.0;
            nm.isActive = 1;

            memberList[memberCount++] = nm;
            saveAllBinaryData();
            printf("\n[SUCCESS] New member '%s' (%s) registered!\n", nm.fullName, nm.userId);
        }
        else if (choice == 2) {
            char uid[16];
            readToken("Enter Member User ID to Clear Fine (or '0' to Cancel): ", uid, sizeof(uid));
            if (strcmp(uid, "0") == 0 || uid[0] == '\0') continue;

            int idx = findMemberIndex(uid);
            if (idx == -1) {
                printf("\n[ERROR] Member ID not found!\n");
                continue;
            }

            if (memberList[idx].pendingFine <= 0.0) {
                printf("\n[INFO] Member '%s' has no pending fines.\n", memberList[idx].fullName);
            } else {
                double cleared = memberList[idx].pendingFine;
                printf("[SUCCESS] Cleared %.2f BDT fine for %s (%s).\n",
                       cleared, memberList[idx].fullName, memberList[idx].userId);
                memberList[idx].pendingFine = 0.0;
                saveAllBinaryData();
                appendAuditLog("FINE_COLLECTED", memberList[idx].userId, "-", cleared);
            }
        }
        else if (choice == 3) {
            char uid[16];
            readToken("Enter Member User ID to Toggle Status (or '0' to Cancel): ", uid, sizeof(uid));
            if (strcmp(uid, "0") == 0 || uid[0] == '\0') continue;

            int idx = findMemberIndex(uid);
            if (idx == -1) {
                printf("\n[ERROR] Member ID not found!\n");
                continue;
            }

            memberList[idx].isActive = !memberList[idx].isActive;
            saveAllBinaryData();
            printf("\n[SUCCESS] Account status updated to: %s\n",
                   memberList[idx].isActive ? "Active" : "Suspended");
        }
        else {
            printf("\n[ERROR] Invalid choice!\n");
        }
    }
}

void adminViewAllCirculationLogs(void) {
    printf("\n=========================================================================================================\n");
    printf("                              ALL BORROWING & RETURN CIRCULATION LOGS                                    \n");
    printf("=========================================================================================================\n");
    printf(" %-8s %-8s %-22s %-10s %-12s %-12s %-12s %-9s %s\n",
           "TXN ID", "BOOK ID", "MEMBER NAME", "USER ID", "ISSUE DATE", "DUE DATE", "RETURN DATE", "FINE", "STATUS");
    printf("---------------------------------------------------------------------------------------------------------\n");

    if (borrowCount == 0) {
        printf(" [INFO] No circulation records found in database.\n");
    } else {
        for (int i = 0; i < borrowCount; i++) {
            printf(" %-8s %-8s %-22.22s %-10s %-12s %-12s %-12s %-9.2f %s\n",
                   borrowLogs[i].transactionId, borrowLogs[i].bookId, borrowLogs[i].userName,
                   borrowLogs[i].userId, borrowLogs[i].issueDate, borrowLogs[i].dueDate,
                   borrowLogs[i].returnDate, borrowLogs[i].fineAmount,
                   borrowLogs[i].isReturned ? "Returned" : "Issued");
        }
    }
    printf("=========================================================================================================\n");
}

/* Reports (FR-8.1 / UC-12) */
void generateReports(void) {
    printf("\n=====================================================================================================\n");
    printf("                                  ADMIN: REPORTS & SUMMARIES                                         \n");
    printf("=====================================================================================================\n");

    int totalCopies = 0, availableCopies = 0;
    for (int i = 0; i < bookCount; i++) {
        totalCopies += bookCatalog[i].totalStock;
        availableCopies += bookCatalog[i].availableCopies;
    }
    printf("\n[1] INVENTORY SUMMARY\n");
    printf("  Distinct Titles    : %d\n", bookCount);
    printf("  Total Copies       : %d\n", totalCopies);
    printf("  Available On Shelf : %d\n", availableCopies);
    printf("  Currently Issued   : %d\n", totalCopies - availableCopies);
    printf("  Registered Members : %d\n", memberCount);

    printf("\n[2] CURRENTLY ISSUED BOOKS\n");
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf(" %-8s %-8s %-30s %-10s %-22s %s\n", "TXN ID", "BOOK ID", "TITLE", "USER ID", "MEMBER NAME", "DUE DATE");
    printf("-----------------------------------------------------------------------------------------------------\n");
    int issued = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (borrowLogs[i].isReturned) continue;
        issued++;
        printf(" %-8s %-8s %-30.30s %-10s %-22.22s %s\n",
               borrowLogs[i].transactionId, borrowLogs[i].bookId, borrowLogs[i].bookTitle,
               borrowLogs[i].userId, borrowLogs[i].userName, borrowLogs[i].dueDate);
    }
    if (!issued) printf(" [INFO] No books are currently issued.\n");

    printf("\n[3] OVERDUE BORROWERS\n");
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf(" %-8s %-8s %-10s %-22s %-12s %-10s %s\n",
           "TXN ID", "BOOK ID", "USER ID", "MEMBER NAME", "DUE DATE", "DAYS LATE", "FINE SO FAR");
    printf("-----------------------------------------------------------------------------------------------------\n");
    char today[16];
    getTodayDate(today);
    long todayDays = dateToTotalDays(today);
    int overdue = 0;
    for (int i = 0; i < borrowCount; i++) {
        if (borrowLogs[i].isReturned) continue;
        long dueDays = dateToTotalDays(borrowLogs[i].dueDate);
        if (dueDays != -1 && todayDays > dueDays) {
            overdue++;
            long late = todayDays - dueDays;
            printf(" %-8s %-8s %-10s %-22.22s %-12s %-10ld %.2f BDT\n",
                   borrowLogs[i].transactionId, borrowLogs[i].bookId, borrowLogs[i].userId,
                   borrowLogs[i].userName, borrowLogs[i].dueDate, late, late * DAILY_FINE_RATE);
        }
    }
    if (!overdue) printf(" [INFO] No overdue borrowers.\n");
    printf("=====================================================================================================\n");
}

/* ------------------------------------------------------------------ */
/*  Dashboards                                                         */
/* ------------------------------------------------------------------ */

void openLibrarianDashboard(void) {
    while (isAdminLoggedIn) {
        printf("\n============================================\n");
        printf("       LIBRARIAN / ADMIN DASHBOARD          \n");
        printf("============================================\n");
        printf("1. Book Inventory & Cataloging Management\n");
        printf("2. Member Registration & Fine Clearance\n");
        printf("3. Issue Book (Borrowing Circulation)\n");
        printf("4. Renew a Member's Loan\n");
        printf("5. Process Book Return & Overdue Penalty\n");
        printf("6. View Member Profile & Loan History\n");
        printf("7. View All Circulation & Fine Logs\n");
        printf("8. Reports (Inventory / Issued / Overdue)\n");
        printf("9. View Audit Log\n");
        printf("0. Logout to Main Menu\n");

        int choice;
        if (!readInt("Enter Choice (0-9): ", &choice)) {
            printf("\n[ERROR] Invalid input! Please enter a number (0-9).\n");
            continue;
        }

        int mIdx;
        switch (choice) {
            case 1: adminManageBooks(); break;
            case 2: adminManageMembers(); break;
            case 3:
                if ((mIdx = promptMemberIndex("Enter Member User ID (or '0' to Cancel): ")) != -1) requestBookBorrow(mIdx);
                break;
            case 4:
                if ((mIdx = promptMemberIndex("Enter Member User ID (or '0' to Cancel): ")) != -1) renewLoan(mIdx);
                break;
            case 5:
                if ((mIdx = promptMemberIndex("Enter Member User ID (or '0' to Cancel): ")) != -1) processBookReturn(mIdx);
                break;
            case 6:
                if ((mIdx = promptMemberIndex("Enter Member User ID (or '0' to Back): ")) != -1) viewMemberCirculationHistory(mIdx);
                break;
            case 7: adminViewAllCirculationLogs(); break;
            case 8: generateReports(); break;
            case 9: adminViewAuditLog(); break;
            case 0:
                isAdminLoggedIn = 0;
                break;
            default:
                printf("\n[ERROR] Invalid choice! Please enter a number (0-9).\n");
        }
    }
}
