/* Simple unit tests for the Library Management System.
   Build and run with:  make test
   Exercises the pure helpers (utils.c) and the lookup/role rules (store.c,
   circulation.c) without touching the console menus or the data files. */

#include <stdio.h>
#include <string.h>
#include "../src/utils.h"
#include "../src/store.h"
#include "../src/circulation.h"

static int testsRun = 0;
static int testsFailed = 0;

#define CHECK(cond) do {                                              \
        testsRun++;                                                   \
        if (!(cond)) {                                                \
            testsFailed++;                                            \
            printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
        }                                                             \
    } while (0)

/* ---------- utils.c ---------- */

static void test_toLowerStr(void) {
    char out[32];
    toLowerStr("BK101 Clean Code", out);
    CHECK(strcmp(out, "bk101 clean code") == 0);
    toLowerStr("", out);
    CHECK(strcmp(out, "") == 0);
}

static void test_equalsIgnoreCase(void) {
    CHECK(equalsIgnoreCase("STU101", "stu101"));
    CHECK(equalsIgnoreCase("Faculty", "FACULTY"));
    CHECK(!equalsIgnoreCase("STU101", "STU102"));
    CHECK(!equalsIgnoreCase("abc", "abcd"));
}

static void test_isValidId(void) {
    CHECK(isValidId("BK101"));
    CHECK(isValidId("abc"));                 /* minimum length 3 */
    CHECK(isValidId("ABCDEFGHIJ12345"));     /* maximum length 15 */
    CHECK(!isValidId("ab"));                 /* too short */
    CHECK(!isValidId("ABCDEFGHIJ123456"));   /* too long */
    CHECK(!isValidId("BK 101"));             /* space not allowed */
    CHECK(!isValidId("BK-101"));             /* symbol not allowed */
    CHECK(!isValidId(""));
}

static void test_dateToTotalDays(void) {
    long a = dateToTotalDays("01-01-2026");
    long b = dateToTotalDays("15-01-2026");
    CHECK(a != -1);
    CHECK(b - a == 14);
    CHECK(dateToTotalDays("01-03-2024") - dateToTotalDays("28-02-2024") == 2); /* leap year */

    CHECK(dateToTotalDays("1-1-2026") == -1);    /* wrong format */
    CHECK(dateToTotalDays("01/01/2026") == -1);  /* wrong separator */
    CHECK(dateToTotalDays("32-01-2026") == -1);  /* bad day */
    CHECK(dateToTotalDays("01-13-2026") == -1);  /* bad month */
    CHECK(dateToTotalDays("01-01-1999") == -1);  /* before 2000 */
    CHECK(dateToTotalDays("ab-cd-efgh") == -1);
}

static void test_addDaysToDate(void) {
    char out[16];
    addDaysToDate("01-01-2026", 14, out);
    CHECK(strcmp(out, "15-01-2026") == 0);
    addDaysToDate("25-12-2026", 30, out);        /* crosses year end */
    CHECK(strcmp(out, "24-01-2027") == 0);
    addDaysToDate("20-02-2024", 10, out);        /* leap February */
    CHECK(strcmp(out, "01-03-2024") == 0);
}

/* ---------- store.c ---------- */

static void seedData(void) {
    bookCount = 0;
    bookCatalog[bookCount++] = (Book){"BK101", "The C Programming Language", "Dennis Ritchie", "Programming", 2, 2, "Available"};
    bookCatalog[bookCount++] = (Book){"BK102", "Clean Code", "Robert C. Martin", "Software Eng", 1, 0, "Issued"};

    memberCount = 0;
    memberList[memberCount++] = (Member){"STU101", "1111", "Test Student", "SWE", "Student", 0, 0.0, 1};
    memberList[memberCount++] = (Member){"FAC201", "3333", "Test Faculty", "SWE", "Faculty", 0, 0.0, 1};

    borrowCount = 0;
}

static void test_findIndex(void) {
    seedData();
    CHECK(findBookIndex("BK101") == 0);
    CHECK(findBookIndex("bk102") == 1);          /* case-insensitive */
    CHECK(findBookIndex("BK999") == -1);
    CHECK(findMemberIndex("FAC201") == 1);
    CHECK(findMemberIndex("stu101") == 0);
    CHECK(findMemberIndex("NOPE") == -1);
}

static void test_roleRules(void) {
    seedData();
    CHECK(roleLimit(&memberList[0]) == STUDENT_LIMIT);
    CHECK(roleLoanDays(&memberList[0]) == STUDENT_DAYS);
    CHECK(roleLimit(&memberList[1]) == FACULTY_LIMIT);
    CHECK(roleLoanDays(&memberList[1]) == FACULTY_DAYS);
}

static void test_updateBookStatus(void) {
    seedData();
    bookCatalog[0].availableCopies = 0;
    updateBookStatus(0);
    CHECK(strcmp(bookCatalog[0].status, "Issued") == 0);

    bookCatalog[1].availableCopies = 1;
    updateBookStatus(1);
    CHECK(strcmp(bookCatalog[1].status, "Available") == 0);
}

/* ---------- circulation.c ---------- */

static void test_hasOverdueBooks(void) {
    char today[16], future[16];
    seedData();
    getTodayDate(today);
    addDaysToDate(today, 7, future);

    /* Loan due in the future: not overdue. */
    borrowLogs[borrowCount++] = (BorrowRecord){"TXN1", "BK101", "The C Programming Language",
        "STU101", "Test Student", "", "", "", 0.0, 0, 0};
    strcpy(borrowLogs[0].issueDate, today);
    strcpy(borrowLogs[0].dueDate, future);
    CHECK(!hasOverdueBooks("STU101"));

    /* Unreturned loan due long ago: overdue. */
    strcpy(borrowLogs[0].dueDate, "01-01-2020");
    CHECK(hasOverdueBooks("STU101"));
    CHECK(hasOverdueBooks("stu101"));             /* case-insensitive ID */
    CHECK(!hasOverdueBooks("FAC201"));            /* other member unaffected */

    /* Same loan once returned: no longer overdue. */
    borrowLogs[0].isReturned = 1;
    CHECK(!hasOverdueBooks("STU101"));
}

int main(void) {
    printf("Running Library Management System tests...\n");

    test_toLowerStr();
    test_equalsIgnoreCase();
    test_isValidId();
    test_dateToTotalDays();
    test_addDaysToDate();
    test_findIndex();
    test_roleRules();
    test_updateBookStatus();
    test_hasOverdueBooks();

    printf("%d checks, %d failed\n", testsRun, testsFailed);
    if (testsFailed == 0) printf("ALL TESTS PASSED\n");
    return testsFailed == 0 ? 0 : 1;
}
