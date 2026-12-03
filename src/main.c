#include <stdio.h>
#include "store.h"
#include "utils.h"
#include "auth.h"
#include "admin.h"
#include "patron.h"

int main(void) {
    loadAllBinaryData();

    while (1) {
        printf("\n============================================\n");
        printf("      UNIVERSITY LIBRARY MANAGEMENT SYSTEM  \n");
        printf("============================================\n");
        printf("1. Student / Faculty Login\n");
        printf("2. Librarian / Admin Login\n");
        printf("0. Exit System\n");

        int mainChoice;
        if (!readInt("Enter Choice (0-2): ", &mainChoice)) {
            printf("\n[ERROR] Invalid Input! Please enter a number (0-2).\n");
            continue;
        }

        if (mainChoice == 1) {
            int mIdx = patronLogin();
            if (mIdx != -1) openPatronMenu(mIdx);
        }
        else if (mainChoice == 2) {
            if (adminLogin()) openLibrarianDashboard();
        }
        else if (mainChoice == 0) {
            saveAllBinaryData();
            printf("\nAll library records saved to binary files. Exiting System. Thank you!\n");
            break;
        }
        else {
            printf("\n[ERROR] Invalid Input! Please enter a number (0-2).\n");
        }
    }

    return 0;
}
