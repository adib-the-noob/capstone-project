#ifndef AUTH_H
#define AUTH_H

/* Librarian and patron authentication (FR-1.x). */

extern int isAdminLoggedIn;

int adminLogin(void);
int patronLogin(void);

#endif
