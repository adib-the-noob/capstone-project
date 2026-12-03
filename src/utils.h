#ifndef UTILS_H
#define UTILS_H

/* String helpers, bounded console input, and date arithmetic. */

void toLowerStr(const char *src, char *dst);
int equalsIgnoreCase(const char *a, const char *b);

void readLine(char *buf, int maxLen);
void readToken(const char *prompt, char *buf, int maxLen);
void readText(const char *prompt, char *buf, int maxLen);
int readInt(const char *prompt, int *out);
int isValidId(const char *s);

void getTodayDate(char *buf);
void addDaysToDate(const char *startDate, int daysToAdd, char *outDate);
long dateToTotalDays(const char *dateStr);

#endif
