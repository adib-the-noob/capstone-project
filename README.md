# Library Management System

A terminal-based Library Management System written in C (C99) for the SE 133 Software Development Capstone Project (Group 02, Fall 2026).

It lets librarians manage books and members, and lets students and faculty search the catalog, borrow, renew and return books. Overdue fines are calculated automatically. All data is saved in binary files on disk.

---

## 1. Requirements

- A C compiler: **GCC**, **Clang** or **MSVC**.
  On Windows, Code::Blocks ships GCC in `C:\Program Files\CodeBlocks\MinGW\bin`.
- *(Optional)* `make` (`mingw32-make` on Windows).

---

## 2. Build

Open a terminal in the `Codes` folder.

**With make:**
```bash
make            # Linux / macOS
mingw32-make    # Windows (MinGW)
```

**Without make (any OS):**
```bash
gcc -std=c99 -Wall -Wextra -o library_management src/*.c
```

**Windows PowerShell / CMD**, if the `src/*.c` wildcard is not expanded:
```powershell
gcc -std=c99 -Wall -Wextra -o library_management.exe src\admin.c src\audit.c src\auth.c src\catalog.c src\circulation.c src\main.c src\patron.c src\store.c src\utils.c
```

**Code::Blocks:** create an empty Console C project, add every `.c` and `.h` file from `src/`, then click **Build and Run**.

To delete the compiled program and the test program: `make clean`.

---

## 3. Run

```bash
./library_management          # Linux / macOS / Git Bash
.\library_management.exe      # Windows PowerShell / CMD
```

> The data files (`books.dat`, `members.dat`, `borrows.dat`, `audit.log`) are created in the **folder you run the program from**. Always run it from the same folder, or your records will seem to be missing.

On the first run the program shows `[INFO] ... not found. Initializing defaults...`. This is normal: it creates the data files with sample books and members.

---

## 4. Run Tests

Unit tests live in `tests/test_main.c`. They check the helper functions (text matching, ID validation, date arithmetic), the book/member lookups, the Student/Faculty loan rules and the overdue check. They use their own sample data in memory and **do not touch** your `.dat` files.

Open a terminal in the project folder.

**With make:**
```bash
make test            # Linux / macOS
mingw32-make test    # Windows (MinGW)
```

**Without make, Linux / macOS / Git Bash:**
```bash
gcc -std=c99 -Wall -Wextra -o run_tests tests/test_main.c $(ls src/*.c | grep -v main.c)
./run_tests
```

**Without make, Windows PowerShell / CMD:**
```powershell
gcc -std=c99 -Wall -Wextra -o run_tests.exe tests\test_main.c src\admin.c src\audit.c src\auth.c src\catalog.c src\circulation.c src\patron.c src\store.c src\utils.c
.\run_tests.exe
```

`src/main.c` is left out because the test file has its own `main()`.

**Expected output:**
```
Running Library Management System tests...
43 checks, 0 failed
ALL TESTS PASSED
```

A failing check prints its file, line and condition, for example `FAIL tests/test_main.c:57: b - a == 14`, and the program exits with code `1` (code `0` when everything passes), so it can be used in CI.

To add a test, write a `static void test_xxx(void)` function that uses `CHECK(condition)`, then call it from `main()` in `tests/test_main.c`.

---

## 5. Default Accounts

| Role | User ID / Username | Password / PIN |
|---|---|---|
| Librarian / Admin | `admin` | `admin123` |
| Student | `STU101` | `1111` |
| Student | `STU102` | `2222` |
| Faculty | `FAC201` | `3333` |

User IDs are not case-sensitive (`stu101` works). PINs and the admin login are case-sensitive.

**Sample books:** `BK101` to `BK106` (C Programming, Algorithms, Clean Code, Database, Operating Systems, Discrete Mathematics).

---

## 6. Library Rules

| Rule | Student | Faculty |
|---|---|---|
| Maximum books at the same time | 3 | 5 |
| Loan period | 14 days | 30 days |
| Renewals per loan | 1 | 1 |
| Overdue fine | 10 BDT per day | 10 BDT per day |

A member **cannot borrow** if any of these is true:
- they have reached their borrowing limit,
- they have an unpaid fine,
- they still hold an overdue book,
- their account is suspended,
- they already have the same book on loan.

A loan **cannot be renewed** if it is already overdue, has already been renewed once, or the member has an unpaid fine.

Dates are always written as **DD-MM-YYYY**, for example `03-12-2026`.

---

## 7. Using the System

Every menu works the same way: type the number of an option and press **Enter**. At most prompts, typing **`0`** cancels or goes back.

### Main Menu
```
1. Student / Faculty Login
2. Librarian / Admin Login
0. Exit System
```
Always leave with **0. Exit System**. All records are saved on exit, and also after every transaction.

---

### 7.1 Student / Faculty (Patron) Menu

Log in with your **User ID** and **PIN**.

| # | Option | What it does |
|---|---|---|
| 1 | View Full Book Catalog | Lists every book with available/total copies and its status (`Available` / `Issued`). |
| 2 | Search Catalog | Search by **title keyword**, **subject keyword** (partial, not case-sensitive) or **exact Book ID**. |
| 3 | Request Book Borrow | Enter a Book ID. If you are eligible, the book is issued and you get a Transaction ID and due date. |
| 4 | Renew a Loan | Enter the Book ID of a book you have on loan. The due date is extended by one more loan period. |
| 5 | Return Book | Enter the Book ID, then press `1` to use today's date as the return date (or `2` to type a date). The fine, if any, is shown and added to your account. |
| 6 | View My Profile & Loan History | Shows your active loans, pending fine and every past transaction. |
| 0 | Logout | Back to the main menu. |

**Example: borrowing a book**
```
Enter Choice (0-6): 3
Enter Book ID to Borrow (e.g. BK101) (or '0' to Cancel): BK103

[SUCCESS] Book successfully issued!
  Transaction ID : TXN001
  Book           : Clean Code (BK103)
  Issue Date     : 03-12-2026
  Scheduled Due  : 17-12-2026 (14 Days)
```

---

### 7.2 Librarian / Admin Dashboard

Log in with username `admin` and password `admin123`.

| # | Option | What it does |
|---|---|---|
| 1 | Book Inventory & Cataloging | **Add** a book (unique ID, title, author, subject, stock), **Update** author, subject and total stock, or **Delete** a book (only if no copies are on loan). |
| 2 | Member Registration & Fine Clearance | **Register** a new Student or Faculty member (ID, PIN, name, department, role), **Clear** a member's fine after payment, or **Activate / Suspend** an account. |
| 3 | Issue Book | Borrow a book on behalf of a member (enter their User ID first). |
| 4 | Renew a Member's Loan | Renew on behalf of a member. |
| 5 | Process Book Return | Return a book on behalf of a member. Option `2` lets you enter a past return date (for example, a book dropped off earlier). |
| 6 | View Member Profile | See any member's loans, fines and history. |
| 7 | View All Circulation Logs | Every borrow and return record in the system. |
| 8 | Reports | Inventory summary, currently issued books, and overdue borrowers with the fine owed so far. |
| 9 | View Audit Log | Time-stamped history of every BORROW, RENEW, RETURN and FINE_COLLECTED event. |
| 0 | Logout | Back to the main menu. |

**Input rules when adding records**
- Book IDs, User IDs and PINs: **3–15 letters or digits**, no spaces or symbols.
- Total stock: at least 1. When updating, it cannot be lower than the number of copies currently on loan.

---

## 8. Typical Workflow (Demo Script)

1. **Admin** logs in → `2` → `1` registers student `STU103` with PIN `4444`.
2. **Admin** → `1` → `1` adds book `BK107`.
3. Log out → **Student** `STU103` logs in → `2` searches "Programming" → `3` borrows `BK101`.
4. Student → `4` renews `BK101` → `6` checks the new due date.
5. **Admin** logs in → `5` processes the return for `STU103`, choosing `2` and entering a date after the due date to show the overdue fine.
6. Admin → `2` → `2` clears the member's fine → `8` opens reports → `9` shows the audit log.

---

## 9. Data Files

| File | Contents | Format |
|---|---|---|
| `books.dat` | Book catalog and stock | Binary |
| `members.dat` | Members, PINs, borrow counts, fines | Binary |
| `borrows.dat` | All borrowing transactions | Binary |
| `audit.log` | Event history | Plain text (open in any editor) |

- If a `.dat` file is **missing or corrupted**, the program shows a warning and creates a clean file with the default data. It does not crash.
- **To reset everything:** close the program and delete the four files above. The next run starts fresh with the sample data.
- Back up these files to keep your data.

---

## 10. Project Structure

```
Codes/
├── Makefile
├── README.md
├── tests/
│   └── test_main.c     Unit tests (run with `make test`)
└── src/
    ├── main.c          Main menu / program entry
    ├── types.h         Record structs and configuration (limits, fine rate)
    ├── store.c/.h      In-memory tables, lookups, binary file load/save
    ├── auth.c/.h       Admin and patron login
    ├── patron.c/.h     Student / Faculty menu
    ├── admin.c/.h      Librarian dashboard, book/member management, reports
    ├── catalog.c/.h    Catalog display and search
    ├── circulation.c/.h Borrow, renew, return, fine calculation, loan history
    ├── audit.c/.h      Audit log writing and viewing
    └── utils.c/.h      Safe input reading, validation, date helpers
```

**Changing the rules:** borrowing limits, loan days, the number of renewals and the fine rate are constants at the top of `src/types.h`. Edit them and rebuild.

---

## 11. Troubleshooting

| Problem | Solution |
|---|---|
| `gcc: command not found` | Install MinGW or Code::Blocks, or add `...\CodeBlocks\MinGW\bin` to your PATH. |
| `make: command not found` on Windows | Use `mingw32-make`, or the plain `gcc` commands in Section 2 (build) and Section 4 (tests). |
| `multiple definition of 'main'` when building tests | Leave `src/main.c` out of the test build command (see Section 4). |
| My books or members disappeared | You ran the program from a different folder. Run it from the folder that contains the `.dat` files. |
| `[WARNING] ... corrupted or in an old format` | The file came from an older version or was damaged. A clean file is created automatically. |
| Login fails for a member | Check the PIN, and ask the admin whether the account is **Suspended** (Admin → 2 → 3). |
| "Invalid Input" on menus | Type only the option number, then press Enter. |
