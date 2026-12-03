#ifndef AUDIT_H
#define AUDIT_H

/* Persistent transaction audit log (FR-8.2). */

void appendAuditLog(const char *event, const char *userId, const char *bookId, double amount);
void adminViewAuditLog(void);

#endif
