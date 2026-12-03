#ifndef CATALOG_H
#define CATALOG_H

#include "types.h"

/* Catalog display and search (FR-4.x). */

void printBookHeader(void);
void printBookRow(const Book *b);
void displayAllBooks(void);
void searchCatalog(void);

#endif
