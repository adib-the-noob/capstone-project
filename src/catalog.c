#include <stdio.h>
#include <string.h>
#include "catalog.h"
#include "store.h"
#include "utils.h"

void printBookHeader(void) {
    printf(" %-10s %-30s %-22s %-15s %-10s %s\n",
           "BOOK ID", "TITLE", "AUTHOR", "SUBJECT", "AVAIL/TOT", "STATUS");
    printf("-----------------------------------------------------------------------------------------------------\n");
}

void printBookRow(const Book *b) {
    char stockStr[16];
    snprintf(stockStr, sizeof(stockStr), "%d / %d", b->availableCopies, b->totalStock);
    printf(" %-10s %-30s %-22s %-15s %-10s %s\n",
           b->bookId, b->title, b->author, b->subject, stockStr, b->status);
}

void displayAllBooks(void) {
    printf("\n=====================================================================================================\n");
    printf("                                  LIBRARY BOOK CATALOG & AVAILABILITY                                \n");
    printf("=====================================================================================================\n");
    printBookHeader();

    if (bookCount == 0) {
        printf(" [INFO] No books available in the library catalog.\n");
    } else {
        for (int i = 0; i < bookCount; i++) printBookRow(&bookCatalog[i]);
    }
    printf("=====================================================================================================\n");
}

void searchCatalog(void) {
    printf("\n============================================\n");
    printf("        SEARCH CATALOG & AVAILABILITY       \n");
    printf("============================================\n");
    printf("Search By:\n");
    printf("  1. Book Title\n");
    printf("  2. Subject Category\n");
    printf("  3. Check Specific Book ID Availability\n");
    printf("  0. Back\n");

    int choice;
    if (!readInt("Enter Choice (0-3): ", &choice)) {
        printf("\n[ERROR] Invalid input!\n");
        return;
    }
    if (choice < 1 || choice > 3) return;

    char keyword[64], lowKey[64];
    const char *prompt = choice == 1 ? "Enter Book Title Keyword: "
                       : choice == 2 ? "Enter Subject Keyword: "
                                     : "Enter Exact Book ID (e.g. BK101): ";
    printf("%s", prompt);
    readLine(keyword, sizeof(keyword));
    if (keyword[0] == '\0') return;
    toLowerStr(keyword, lowKey);

    printf("\n-----------------------------------------------------------------------------------------------------\n");
    printBookHeader();

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        int match = 0;
        if (choice == 1) {
            char lowTitle[64];
            toLowerStr(bookCatalog[i].title, lowTitle);
            match = strstr(lowTitle, lowKey) != NULL;
        } else if (choice == 2) {
            char lowSubj[32];
            toLowerStr(bookCatalog[i].subject, lowSubj);
            match = strstr(lowSubj, lowKey) != NULL;
        } else {
            match = equalsIgnoreCase(bookCatalog[i].bookId, keyword);
        }

        if (match) {
            found = 1;
            printBookRow(&bookCatalog[i]);
        }
    }

    if (!found) {
        printf(" [INFO] No matching book records found for '%s'.\n", keyword);
    }
    printf("-----------------------------------------------------------------------------------------------------\n");
}
