#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "store.h"
#include "utils.h"

int isAdminLoggedIn = 0;
const char ADMIN_USER[20] = "admin";
const char ADMIN_PASS[20] = "admin123";

int adminLogin(void) {
    char user[32], pass[32];
    printf("\n============================================\n");
    printf("       LIBRARIAN / ADMIN LOGIN PORTAL       \n");
    printf("============================================\n");
    readToken("Enter Admin Username (or '0' to Cancel): ", user, sizeof(user));
    if (strcmp(user, "0") == 0) return 0;
    readToken("Enter Admin Password : ", pass, sizeof(pass));

    if (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0) {
        isAdminLoggedIn = 1;
        printf("\n[SUCCESS] Librarian Authentication Successful!\n");
        return 1;
    }

    printf("\n[ERROR] Invalid Administrator Credentials!\n");
    return 0;
}

/* Returns the member index on success, -1 otherwise. */
int patronLogin(void) {
    char userId[16], pin[16];
    printf("\n============================================\n");
    printf("          STUDENT / FACULTY LOGIN           \n");
    printf("============================================\n");
    readToken("Enter User ID (or '0' to Cancel): ", userId, sizeof(userId));
    if (strcmp(userId, "0") == 0 || userId[0] == '\0') return -1;
    readToken("Enter PIN : ", pin, sizeof(pin));

    int idx = findMemberIndex(userId);
    if (idx == -1 || strcmp(memberList[idx].pin, pin) != 0) {
        printf("\n[ERROR] Invalid User ID or PIN!\n");
        return -1;
    }
    if (!memberList[idx].isActive) {
        printf("\n[ERROR] Account is suspended. Please contact the librarian.\n");
        return -1;
    }
    printf("\n[SUCCESS] Welcome, %s (%s)!\n", memberList[idx].fullName, memberList[idx].role);
    return idx;
}
