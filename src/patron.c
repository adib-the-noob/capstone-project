#include <stdio.h>
#include "patron.h"
#include "catalog.h"
#include "circulation.h"
#include "store.h"
#include "utils.h"

void openPatronMenu(int mIdx) {
    while (1) {
        printf("\n============================================\n");
        printf("   PATRON MENU: %s (%s)\n", memberList[mIdx].fullName, memberList[mIdx].userId);
        printf("============================================\n");
        printf("1. View Full Book Catalog & Availability\n");
        printf("2. Search Catalog (Title / Subject / ID)\n");
        printf("3. Request Book Borrow\n");
        printf("4. Renew a Loan\n");
        printf("5. Return Book & Overdue Fine Assessment\n");
        printf("6. View My Profile & Loan History\n");
        printf("0. Logout\n");

        int choice;
        if (!readInt("Enter Choice (0-6): ", &choice)) {
            printf("\n[ERROR] Invalid input! Please enter a number (0-6).\n");
            continue;
        }

        if (choice == 1) displayAllBooks();
        else if (choice == 2) searchCatalog();
        else if (choice == 3) requestBookBorrow(mIdx);
        else if (choice == 4) renewLoan(mIdx);
        else if (choice == 5) processBookReturn(mIdx);
        else if (choice == 6) viewMemberCirculationHistory(mIdx);
        else if (choice == 0) break;
        else printf("\n[ERROR] Invalid choice! Please enter a number (0-6).\n");
    }
}
