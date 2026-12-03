#ifndef CIRCULATION_H
#define CIRCULATION_H

/* Borrow, renew and return workflows (FR-5.x, FR-6.x). Each takes a member index. */

int hasOverdueBooks(const char *userId);
int promptMemberIndex(const char *prompt);
void requestBookBorrow(int mIdx);
void renewLoan(int mIdx);
void processBookReturn(int mIdx);
void viewMemberCirculationHistory(int mIdx);

#endif
