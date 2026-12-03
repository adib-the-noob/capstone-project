#include <stdio.h>
#include <time.h>
#include "audit.h"
#include "types.h"

void appendAuditLog(const char *event, const char *userId, const char *bookId, double amount) {
    FILE *af = fopen(AUDIT_FILE, "a");
    if (af == NULL) {
        printf("[WARNING] Could not write to %s.\n", AUDIT_FILE);
        return;
    }
    time_t now = time(NULL);
    char stamp[24];
    strftime(stamp, sizeof(stamp), "%d-%m-%Y %H:%M:%S", localtime(&now));
    fprintf(af, "%s | %-14s | User: %-8s | Book: %-8s | Amount: %.2f BDT\n",
            stamp, event, userId, bookId, amount);
    fclose(af);
}

void adminViewAuditLog(void) {
    printf("\n=====================================================================================================\n");
    printf("                                     PERSISTENT TRANSACTION AUDIT LOG                                \n");
    printf("=====================================================================================================\n");
    FILE *af = fopen(AUDIT_FILE, "r");
    if (af == NULL) {
        printf(" [INFO] No audit events recorded yet.\n");
    } else {
        char line[256];
        int any = 0;
        while (fgets(line, sizeof(line), af) != NULL) {
            printf(" %s", line);
            any = 1;
        }
        if (!any) printf(" [INFO] No audit events recorded yet.\n");
        fclose(af);
    }
    printf("=====================================================================================================\n");
}
