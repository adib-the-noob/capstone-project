#ifndef STORE_H
#define STORE_H

#include "types.h"

/* In-memory data tables, lookups, role rules and binary-file persistence. */

extern Book bookCatalog[MAX_BOOKS];
extern int bookCount;
extern Member memberList[MAX_USERS];
extern int memberCount;
extern BorrowRecord borrowLogs[MAX_BORROWS];
extern int borrowCount;

int roleLimit(const Member *m);
int roleLoanDays(const Member *m);
void updateBookStatus(int idx);
int findBookIndex(const char *bookId);
int findMemberIndex(const char *userId);

void saveAllBinaryData(void);
void loadAllBinaryData(void);

#endif
