#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "utils.h"
#include "store.h"

void toLowerStr(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

int equalsIgnoreCase(const char *a, const char *b) {
    char la[128], lb[128];
    if (strlen(a) >= sizeof(la) || strlen(b) >= sizeof(lb)) return 0;
    toLowerStr(a, la);
    toLowerStr(b, lb);
    return strcmp(la, lb) == 0;
}

/* Reads one full line (bounded). Overlong input is discarded, never left
   in the buffer. On EOF the data is saved and the program exits cleanly. */
void readLine(char *buf, int maxLen) {
    if (fgets(buf, maxLen, stdin) == NULL) {
        printf("\n[INFO] Input closed. Saving records and exiting.\n");
        saveAllBinaryData();
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
}

/* Prompts and reads one whitespace-free token (IDs, PINs, dates). */
void readToken(const char *prompt, char *buf, int maxLen) {
    char tmp[128];
    printf("%s", prompt);
    readLine(tmp, sizeof(tmp));
    char *p = tmp;
    while (isspace((unsigned char)*p)) p++;
    size_t n = strcspn(p, " \t");
    if (n >= (size_t)maxLen) n = (size_t)maxLen - 1;
    memcpy(buf, p, n);
    buf[n] = '\0';
}

/* Prompts and reads a non-empty text field into buf (bounded). */
void readText(const char *prompt, char *buf, int maxLen) {
    do {
        printf("%s", prompt);
        readLine(buf, maxLen);
        if (buf[0] == '\0') printf("[ERROR] This field cannot be empty.\n");
    } while (buf[0] == '\0');
}

/* Prompts for an integer; returns 1 on success, 0 on invalid input. */
int readInt(const char *prompt, int *out) {
    char buf[32];
    printf("%s", prompt);
    readLine(buf, sizeof(buf));
    char *end;
    long v = strtol(buf, &end, 10);
    if (end == buf) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return 0;
    *out = (int)v;
    return 1;
}

/* IDs/PINs: 3-15 letters or digits only (NFR-3.1). */
int isValidId(const char *s) {
    size_t n = strlen(s);
    if (n < 3 || n > 15) return 0;
    for (size_t i = 0; i < n; i++) {
        if (!isalnum((unsigned char)s[i])) return 0;
    }
    return 1;
}

void getTodayDate(char *buf) {
    time_t now = time(NULL);
    struct tm *ltm = localtime(&now);
    strftime(buf, 16, "%d-%m-%Y", ltm);
}

void addDaysToDate(const char *startDate, int daysToAdd, char *outDate) {
    int d = (startDate[0] - '0') * 10 + (startDate[1] - '0');
    int m = (startDate[3] - '0') * 10 + (startDate[4] - '0');
    int y = atoi(startDate + 6);

    struct tm t = {0};
    t.tm_mday = d + daysToAdd;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    mktime(&t);
    strftime(outDate, 16, "%d-%m-%Y", &t);
}

long dateToTotalDays(const char *dateStr) {
    if (strlen(dateStr) != 10 || dateStr[2] != '-' || dateStr[5] != '-') return -1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)dateStr[i])) return -1;
    }
    int d = (dateStr[0] - '0') * 10 + (dateStr[1] - '0');
    int m = (dateStr[3] - '0') * 10 + (dateStr[4] - '0');
    int y = atoi(dateStr + 6);
    if (y < 2000 || m < 1 || m > 12 || d < 1 || d > 31) return -1;

    struct tm t = {0};
    t.tm_mday = d;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    time_t epoch = mktime(&t);
    if (epoch == (time_t)-1) return -1;
    return (long)(epoch / 86400);
}
