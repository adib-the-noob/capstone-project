#include <stdio.h>
#include <string.h>
#include "store.h"
#include "utils.h"

Book bookCatalog[MAX_BOOKS];
int bookCount = 0;

Member memberList[MAX_USERS];
int memberCount = 0;

BorrowRecord borrowLogs[MAX_BORROWS];
int borrowCount = 0;

int roleLimit(const Member *m) {
    return strcmp(m->role, "Faculty") == 0 ? FACULTY_LIMIT : STUDENT_LIMIT;
}

int roleLoanDays(const Member *m) {
    return strcmp(m->role, "Faculty") == 0 ? FACULTY_DAYS : STUDENT_DAYS;
}

void updateBookStatus(int idx) {
    if (bookCatalog[idx].availableCopies > 0) {
        strcpy(bookCatalog[idx].status, "Available");
    } else {
        strcpy(bookCatalog[idx].status, "Issued");
    }
}

int findBookIndex(const char *bookId) {
    for (int i = 0; i < bookCount; i++) {
        if (equalsIgnoreCase(bookCatalog[i].bookId, bookId)) {
            return i;
        }
    }
    return -1;
}

int findMemberIndex(const char *userId) {
    for (int i = 0; i < memberCount; i++) {
        if (equalsIgnoreCase(memberList[i].userId, userId)) {
            return i;
        }
    }
    return -1;
}

int writeTable(const char *file, const void *data, size_t size, int count) {
    FILE *f = fopen(file, "wb");
    if (f == NULL) return 0;
    int magic = DATA_MAGIC;
    int ok = fwrite(&magic, sizeof(int), 1, f) == 1 &&
             fwrite(&count, sizeof(int), 1, f) == 1 &&
             (count == 0 || fwrite(data, size, (size_t)count, f) == (size_t)count);
    if (fclose(f) != 0) ok = 0;
    return ok;
}

void saveAllBinaryData(void) {
    if (!writeTable("books.dat", bookCatalog, sizeof(Book), bookCount))
        printf("\n[ERROR] Failed to write book records to books.dat!\n");
    if (!writeTable("members.dat", memberList, sizeof(Member), memberCount))
        printf("\n[ERROR] Failed to write member records to members.dat!\n");
    if (!writeTable("borrows.dat", borrowLogs, sizeof(BorrowRecord), borrowCount))
        printf("\n[ERROR] Failed to write borrowing logs to borrows.dat!\n");
}

/* Returns 1 when a valid table was loaded, 0 when missing/corrupt.
   *count is only meaningful when 1 is returned. */
int readTable(const char *file, void *data, size_t size, int maxCount, int *count) {
    FILE *f = fopen(file, "rb");
    if (f == NULL) {
        printf("[INFO] %s not found. Initializing defaults...\n", file);
        return 0;
    }
    int magic = 0, n = 0, ok = 1;
    if (fread(&magic, sizeof(int), 1, f) != 1 || magic != DATA_MAGIC ||
        fread(&n, sizeof(int), 1, f) != 1 || n < 0 || n > maxCount) {
        printf("[WARNING] %s is corrupted or in an old format. Generating a clean file...\n", file);
        ok = 0;
    } else if (n > 0 && fread(data, size, (size_t)n, f) != (size_t)n) {
        printf("[WARNING] Incomplete data in %s. Generating a clean file...\n", file);
        ok = 0;
    }
    fclose(f);
    if (ok) *count = n;
    return ok;
}

void loadAllBinaryData(void) {
    int ok;

    ok = readTable("books.dat", bookCatalog, sizeof(Book), MAX_BOOKS, &bookCount);
    if (!ok || bookCount == 0) {
        bookCount = 0;
        bookCatalog[bookCount++] = (Book){"BK101", "The C Programming Language", "Dennis Ritchie", "Programming", 5, 5, "Available"};
        bookCatalog[bookCount++] = (Book){"BK102", "Introduction to Algorithms", "Thomas H. Cormen", "Algorithms", 4, 4, "Available"};
        bookCatalog[bookCount++] = (Book){"BK103", "Clean Code", "Robert C. Martin", "Software Eng", 3, 3, "Available"};
        bookCatalog[bookCount++] = (Book){"BK104", "Database System Concepts", "Abraham Silberschatz", "Database", 4, 4, "Available"};
        bookCatalog[bookCount++] = (Book){"BK105", "Operating System Concepts", "Abraham Silberschatz", "Operating Sys", 3, 3, "Available"};
        bookCatalog[bookCount++] = (Book){"BK106", "Discrete Mathematics", "Kenneth H. Rosen", "Mathematics", 6, 6, "Available"};
    }

    ok = readTable("members.dat", memberList, sizeof(Member), MAX_USERS, &memberCount);
    if (!ok || memberCount == 0) {
        memberCount = 0;
        memberList[memberCount++] = (Member){"STU101", "1111", "Md As Sami Rahman", "SWE", "Student", 0, 0.0, 1};
        memberList[memberCount++] = (Member){"STU102", "2222", "Nusrat Jahan", "CSE", "Student", 0, 0.0, 1};
        memberList[memberCount++] = (Member){"FAC201", "3333", "Most. Munira Tabassum Mou", "SWE", "Faculty", 0, 0.0, 1};
        printf("[INFO] Default member PINs: STU101=1111, STU102=2222, FAC201=3333\n");
    }

    ok = readTable("borrows.dat", borrowLogs, sizeof(BorrowRecord), MAX_BORROWS, &borrowCount);
    if (!ok) borrowCount = 0;

    saveAllBinaryData();
}
