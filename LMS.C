#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#define RESET "\033[0m"
#define BOLD "\033[1m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define BLUE "\033[34m"
#define MAX_BOOKS 200
#define MAX_MEMBERS 100
#define MAX_TITLE_LEN 50
#define MAX_NAME_LEN 40
#define MAX_ISBN_LEN 15
#define MAX_SEARCH_TERM_LEN 50

#define MAX_BOOKS_PER_MEMBER 5


// 1. Structure for a single Book record
typedef struct {
    int id;
    char title[MAX_TITLE_LEN];
    char author[MAX_NAME_LEN];
    char isbn[MAX_ISBN_LEN];
    int year;
    int isIssued;
    int issuedToMemberId;
} Book;

// 2. Structure for a Library Member record
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char phone[15];
    int numBooksIssued;
} Member;


Book bookList[MAX_BOOKS];
Member memberList[MAX_MEMBERS];

size_t bookCount = 0;
size_t memberCount = 0;

// --- Function Prototypes ---

// Utility
void clearInputBuffer();
int getIntInput(const char *prompt, int *value);
int findBookIndex(int id);
int findMemberIndex(int id);
int generateNextId(int isBook);
void displayBookDetails(const Book *book);
void displayMemberDetails(const Member *member);

// Book Management
void addBook();
void listAllBooks();
void searchBook();
void deleteBook();

// Member Management
void addMember();
void listAllMembers();
void searchMember();
void deleteMember();

// Transaction Management
void issueBook();
void returnBook();

// Menu Display
void displayMainMenu();
void bookMenu();
void memberMenu();
void transactionMenu();


int main() {
    int choice = 0;

    // The program runs entirely in memory. Data is not loaded or saved.
    printf(YELLOW "[INFO] Program started. Data is not saved between sessions.\n" RESET);

    do {
        displayMainMenu();

        if (!getIntInput("Enter your choice: ", &choice)) {
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: bookMenu(); break;
            case 2: memberMenu(); break;
            case 3: transactionMenu(); break;
            case 4: printf(YELLOW "\nThank you for using the Library Management System. Exiting..." RESET "\n"); break;
            default: printf(RED "\n[ERROR] Invalid choice. Please select a number from 1-4." RESET "\n");
        }
    } while (choice != 4);

    return 0;
}

// 
// UTILITY FUNCTIONS 
// 

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int getIntInput(const char *prompt, int *value) {
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        printf(RED "\n[ERROR] Invalid input. Please enter a whole number.\n" RESET);
        clearInputBuffer();
        return 0;
    }
    clearInputBuffer();
    return 1;
}

int generateNextId(int isBook) {
    int maxId = 0;
    size_t i;

    if (isBook) {
        if (bookCount == 0) return 1001;
        for (i = 0; i < bookCount; i++) {
            if (bookList[i].id > maxId) maxId = bookList[i].id;
        }
    } else {
        if (memberCount == 0) return 5001;
        for (i = 0; i < memberCount; i++) {
            if (memberList[i].id > maxId) maxId = memberList[i].id;
        }
    }
    return maxId + 1;
}

int findBookIndex(int id) {
    size_t i;
    for (i = 0; i < bookCount; i++) {
        if (bookList[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

int findMemberIndex(int id) {
    size_t i;
    for (i = 0; i < memberCount; i++) {
        if (memberList[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

void displayBookDetails(const Book *book) {
    printf(CYAN "--------------------------------------------------------" RESET "\n");
    printf(BOLD "  Book ID: %d" RESET "\n", book->id);
    printf("  Title: %s\n", book->title);
    printf("  Author: %s\n", book->author);
    printf("  ISBN: %s\n", book->isbn);
    printf("  Pub Year: %d\n", book->year);
    printf("  Status: %s\n", book->isIssued ? RED "ISSUED" RESET : GREEN "AVAILABLE" RESET);
    if (book->isIssued) {
        printf("  Issued to Member ID: %d\n", book->issuedToMemberId);
    }
    printf(CYAN "--------------------------------------------------------" RESET "\n");
}

void displayMemberDetails(const Member *member) {
    printf(CYAN "--------------------------------------------------------" RESET "\n");
    printf(BOLD "  Member ID: %d" RESET "\n", member->id);
    printf("  Name: %s\n", member->name);
    printf("  Phone: %s\n", member->phone);
    printf("  Books Issued: %d/%d (Max)" "\n", member->numBooksIssued, MAX_BOOKS_PER_MEMBER);
    printf(CYAN "--------------------------------------------------------" RESET "\n");
}

// 
// BOOK MANAGEMENT FUNCTIONS 
// 

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf(RED "\n[ERROR] Library storage is full. Cannot add more books (Max %d)." RESET "\n", MAX_BOOKS);
        return;
    }

    printf(BOLD "\n--- ADD NEW BOOK ---\n" RESET);
    Book newBook;

    newBook.id = generateNextId(1);
    printf("Book ID automatically assigned: " GREEN "%d" RESET "\n", newBook.id);

    printf("Enter Title: ");
    fgets(newBook.title, MAX_TITLE_LEN, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0;

    printf("Enter Author: ");
    fgets(newBook.author, MAX_NAME_LEN, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = 0;

    printf("Enter ISBN (Max %d chars): ", MAX_ISBN_LEN - 1);
    fgets(newBook.isbn, MAX_ISBN_LEN, stdin);
    newBook.isbn[strcspn(newBook.isbn, "\n")] = 0;

    while (!getIntInput("Enter Publication Year (YYYY): ", &newBook.year) || newBook.year < 1000 || newBook.year > 9999) {
        printf(RED "[ERROR] Invalid year. Enter a 4-digit year.\n" RESET);
    }

    newBook.isIssued = 0;
    newBook.issuedToMemberId = 0;

    bookList[bookCount] = newBook;
    bookCount++;

    printf(GREEN "\n[SUCCESS] Book '%s' added with ID %d.\n" RESET, newBook.title, newBook.id);
}

void listAllBooks() {
    if (bookCount == 0) {
        printf(YELLOW "\n[INFO] The book catalog is empty.\n" RESET);
        return;
    }

    printf(BOLD "\n--- ALL BOOKS IN CATALOG (%zu Total) ---\n" RESET, bookCount);
    printf(CYAN "-------------------------------------------------------------------------------------------------------\n" RESET);
    printf(BOLD "| %-6s | %-30s | %-20s | %-12s | %-4s | %-9s | %-12s |\n" RESET,
           "ID", "TITLE", "AUTHOR", "ISBN", "YEAR", "STATUS", "MEMBER ID");
    printf(CYAN "-------------------------------------------------------------------------------------------------------\n" RESET);
    
    size_t i;
    for (i = 0; i < bookCount; i++) {
        const char *status = bookList[i].isIssued ? (RED "ISSUED" RESET) : (GREEN "AVAIL" RESET);
        printf("| %-6d | %-30.30s | %-20.20s | %-12s | %-4d | %s | %-12d |\n",
               bookList[i].id,
               bookList[i].title,
               bookList[i].author,
               bookList[i].isbn,
               bookList[i].year,
               status,
               bookList[i].issuedToMemberId);
    }
    printf(CYAN "-------------------------------------------------------------------------------------------------------\n" RESET);
}

void searchBook() {
    if (bookCount == 0) {
        printf(YELLOW "\n[INFO] Catalog is empty. Cannot search.\n" RESET);
        return;
    }

    int choice;
    printf(BOLD "\n--- SEARCH BOOK ---\n" RESET);
    printf("Search by: 1. Book ID | 2. Title Keyword | 3. Author Name\n");

    if (!getIntInput("Enter choice (1-3): ", &choice) || choice < 1 || choice > 3) {
        printf(RED "[ERROR] Invalid choice.\n" RESET);
        return;
    }

    char searchTerm[MAX_SEARCH_TERM_LEN];
    int searchId = -1;
    size_t foundCount = 0;

    if (choice == 1) {
        if (!getIntInput("Enter Book ID: ", &searchId)) {
            return;
        }
    } else {
        printf("Enter search term (Max %d chars): ", MAX_SEARCH_TERM_LEN - 1);
        fgets(searchTerm, MAX_SEARCH_TERM_LEN, stdin);
        searchTerm[strcspn(searchTerm, "\n")] = 0;
        printf(BLUE "\nSearching for: '%s'...\n" RESET, searchTerm);
    }

    size_t i;
    for (i = 0; i < bookCount; i++) {
        int match = 0;
        if (choice == 1 && bookList[i].id == searchId) {
            match = 1;
        } else if (choice == 2 && strstr(bookList[i].title, searchTerm) != NULL) {
            match = 1;
        } else if (choice == 3 && strstr(bookList[i].author, searchTerm) != NULL) {
            match = 1;
        }

        if (match) {
            displayBookDetails(&bookList[i]);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf(YELLOW "\n[INFO] No books matched the search criteria.\n" RESET);
    } else {
        printf(GREEN "\n[INFO] Found %zu matching book(s).\n" RESET, foundCount);
    }
}

void deleteBook() {
    if (bookCount == 0) {
        printf(YELLOW "\n[INFO] Catalog is empty. Nothing to delete.\n" RESET);
        return;
    }

    int deleteId;
    printf(BOLD "\n--- DELETE BOOK ---\n" RESET);

    if (!getIntInput("Enter Book ID to delete: ", &deleteId)) {
        return;
    }

    int index = findBookIndex(deleteId);

    if (index != -1) {
        if (bookList[index].isIssued) {
            printf(RED "[ERROR] Book '%s' (ID %d) is currently issued to Member %d and cannot be deleted until returned.\n" RESET,
                   bookList[index].title, deleteId, bookList[index].issuedToMemberId);
            return;
        }

        char deletedTitle[MAX_TITLE_LEN];
        strcpy(deletedTitle, bookList[index].title);

        size_t i;
        for (i = (size_t)index; i < bookCount - 1; i++) {
            bookList[i] = bookList[i + 1];
        }
        bookCount--;
        printf(GREEN "\n[SUCCESS] Book '%s' (ID %d) has been permanently deleted.\n" RESET, deletedTitle, deleteId);
    } else {
        printf(RED "\n[ERROR] Book with ID %d not found.\n" RESET, deleteId);
    }
}

// 
// MEMBER MANAGEMENT FUNCTIONS 
// 

void addMember() {
    if (memberCount >= MAX_MEMBERS) {
        printf(RED "\n[ERROR] Library membership limit reached (Max %d)." RESET "\n", MAX_MEMBERS);
        return;
    }

    printf(BOLD "\n--- REGISTER NEW MEMBER ---\n" RESET);
    Member newMember;

    newMember.id = generateNextId(0);
    printf("Member ID automatically assigned: " GREEN "%d" RESET "\n", newMember.id);

    printf("Enter Member Full Name: ");
    fgets(newMember.name, MAX_NAME_LEN, stdin);
    newMember.name[strcspn(newMember.name, "\n")] = 0;

    printf("Enter Phone Number (Max 14 chars): ");
    fgets(newMember.phone, 15, stdin);
    newMember.phone[strcspn(newMember.phone, "\n")] = 0;

    newMember.numBooksIssued = 0;

    memberList[memberCount] = newMember;
    memberCount++;

    printf(GREEN "\n[SUCCESS] Member '%s' registered with ID %d.\n" RESET, newMember.name, newMember.id);
}

void listAllMembers() {
    if (memberCount == 0) {
        printf(YELLOW "\n[INFO] No members registered yet.\n" RESET);
        return;
    }

    printf(BOLD "\n--- ALL REGISTERED MEMBERS (%zu Total) ---\n" RESET, memberCount);
    printf(CYAN "------------------------------------------------------------------------\n" RESET);
    printf(BOLD "| %-8s | %-30s | %-15s | %-12s |\n" RESET,
           "ID", "NAME", "PHONE", "BOOKS ISSUED");
    printf(CYAN "------------------------------------------------------------------------\n" RESET);
    
    size_t i;
    for (i = 0; i < memberCount; i++) {
        printf("| %-8d | %-30.30s | %-15s | %-12d |\n",
               memberList[i].id,
               memberList[i].name,
               memberList[i].phone,
               memberList[i].numBooksIssued);
    }
    printf(CYAN "------------------------------------------------------------------------\n" RESET);
}

void searchMember() {
    if (memberCount == 0) {
        printf(YELLOW "\n[INFO] No members to search.\n" RESET);
        return;
    }

    int choice;
    printf(BOLD "\n--- SEARCH MEMBER ---\n" RESET);
    printf("Search by: 1. Member ID | 2. Member Name Keyword\n");

    if (!getIntInput("Enter choice (1-2): ", &choice) || choice < 1 || choice > 2) {
        printf(RED "[ERROR] Invalid choice.\n" RESET);
        return;
    }

    char searchTerm[MAX_SEARCH_TERM_LEN];
    int searchId = -1;
    size_t foundCount = 0;

    if (choice == 1) {
        if (!getIntInput("Enter Member ID: ", &searchId)) {
            return;
        }
    } else {
        printf("Enter search term (Max %d chars): ", MAX_SEARCH_TERM_LEN - 1);
        fgets(searchTerm, MAX_SEARCH_TERM_LEN, stdin);
        searchTerm[strcspn(searchTerm, "\n")] = 0;
        printf(BLUE "\nSearching for: '%s'...\n" RESET, searchTerm);
    }

    size_t i;
    for (i = 0; i < memberCount; i++) {
        int match = 0;
        if (choice == 1 && memberList[i].id == searchId) {
            match = 1;
        } else if (choice == 2 && strstr(memberList[i].name, searchTerm) != NULL) {
            match = 1;
        }

        if (match) {
            displayMemberDetails(&memberList[i]);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf(YELLOW "\n[INFO] No members matched the search criteria.\n" RESET);
    } else {
        printf(GREEN "\n[INFO] Found %zu matching member(s).\n" RESET, foundCount);
    }
}

void deleteMember() {
    if (memberCount == 0) {
        printf(YELLOW "\n[INFO] No members registered. Nothing to delete.\n" RESET);
        return;
    }

    int deleteId;
    printf(BOLD "\n--- DELETE MEMBER ---\n" RESET);

    if (!getIntInput("Enter Member ID to delete: ", &deleteId)) {
        return;
    }

    int index = findMemberIndex(deleteId);

    if (index != -1) {
        if (memberList[index].numBooksIssued > 0) {
            printf(RED "[ERROR] Member '%s' (ID %d) currently has %d book(s) issued. Cannot delete until all are returned.\n" RESET,
                   memberList[index].name, deleteId, memberList[index].numBooksIssued);
            return;
        }

        char deletedName[MAX_NAME_LEN];
        strcpy(deletedName, memberList[index].name);

        size_t i;
        for (i = (size_t)index; i < memberCount - 1; i++) {
            memberList[i] = memberList[i + 1];
        }
        memberCount--;
        printf(GREEN "\n[SUCCESS] Member '%s' (ID %d) has been removed from the system.\n" RESET, deletedName, deleteId);
    } else {
        printf(RED "\n[ERROR] Member with ID %d not found.\n" RESET, deleteId);
    }
}


// 
// TRANSACTION FUNCTIONS 
// 

void issueBook() {
    printf(BOLD "\n--- ISSUE BOOK ---\n" RESET);
    int bookId, memberId;

    if (!getIntInput("Enter Book ID to issue: ", &bookId)) return;
    if (!getIntInput("Enter Member ID: ", &memberId)) return;

    int bookIdx = findBookIndex(bookId);
    int memberIdx = findMemberIndex(memberId);

    if (bookIdx == -1) {
        printf(RED "[ERROR] Book with ID %d not found.\n" RESET, bookId);
        return;
    }
    if (memberIdx == -1) {
        printf(RED "[ERROR] Member with ID %d not found.\n" RESET, memberId);
        return;
    }

    if (bookList[bookIdx].isIssued) {
        printf(YELLOW "[WARNING] Book '%s' is already issued to Member %d.\n" RESET, bookList[bookIdx].title, bookList[bookIdx].issuedToMemberId);
        return;
    }

    if (memberList[memberIdx].numBooksIssued >= MAX_BOOKS_PER_MEMBER) {
        printf(RED "[ERROR] Member '%s' has reached the maximum issue limit (%d books).\n" RESET, memberList[memberIdx].name, MAX_BOOKS_PER_MEMBER);
        return;
    }

    bookList[bookIdx].isIssued = 1;
    bookList[bookIdx].issuedToMemberId = memberId;
    memberList[memberIdx].numBooksIssued++;

    printf(GREEN "\n[SUCCESS] Book '%s' successfully issued to Member '%s' (ID: %d).\n" RESET,
           bookList[bookIdx].title, memberList[memberIdx].name, memberId);
}

void returnBook() {
    printf(BOLD "\n--- RETURN BOOK ---\n" RESET);
    int bookId;

    if (!getIntInput("Enter Book ID to return: ", &bookId)) return;

    int bookIdx = findBookIndex(bookId);

    if (bookIdx == -1) {
        printf(RED "[ERROR] Book with ID %d not found.\n" RESET, bookId);
        return;
    }

    if (!bookList[bookIdx].isIssued) {
        printf(YELLOW "[WARNING] Book '%s' is already marked as available.\n" RESET, bookList[bookIdx].title);
        return;
    }

    int memberId = bookList[bookIdx].issuedToMemberId;
    int memberIdx = findMemberIndex(memberId);

    bookList[bookIdx].isIssued = 0;
    bookList[bookIdx].issuedToMemberId = 0;

    if (memberIdx != -1) {
        memberList[memberIdx].numBooksIssued--;
        printf(GREEN "\n[SUCCESS] Book '%s' returned by Member '%s' (ID: %d).\n" RESET,
               bookList[bookIdx].title, memberList[memberIdx].name, memberId);
    } else {
        printf(YELLOW "\n[SUCCESS] Book '%s' returned. WARNING: Issuing member record not found (ID: %d), but book is now available.\n" RESET, bookList[bookIdx].title, memberId);
    }
}


// 
// MENU FUNCTIONS 
// 

void displayMainMenu() {
    printf(BOLD "\n=======================================================\n" RESET);
    printf(BOLD GREEN "           LMS Main Menu (Library Interface)           \n" RESET);
    printf(BOLD "=======================================================\n" RESET);
    printf("1. " CYAN "Book Management" RESET " (Add, List, Search, Delete books)\n");
    printf("2. " CYAN "Member Management" RESET " (Register, List, Search, Delete members)\n");
    printf("3. " CYAN "Transactions" RESET " (Handle issuing and returning books)\n");
    printf("4. " RED "Exit" RESET " (Closes the program)\n");
    printf(BOLD "-------------------------------------------------------\n" RESET);
}

void bookMenu() {
    int choice;
    do {
        printf(BOLD "\n--- BOOK MANAGEMENT ---\n" RESET);
        printf("1. Add New Book\n");
        printf("2. List All Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Back to Main Menu\n");
        printf(BOLD "-----------------------\n" RESET);

        if (!getIntInput("Enter choice: ", &choice)) {
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: listAllBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: printf(YELLOW "\nReturning to Main Menu...\n" RESET); break;
            default: printf(RED "\n[ERROR] Invalid choice. Select 1-5.\n" RESET);
        }
    } while (choice != 5);
}

void memberMenu() {
    int choice;
    do {
        printf(BOLD "\n--- MEMBER MANAGEMENT ---\n" RESET);
        printf("1. Register New Member\n");
        printf("2. List All Members\n");
        printf("3. Search Member\n");
        printf("4. Delete Member\n");
        printf("5. Back to Main Menu\n");
        printf(BOLD "-------------------------\n" RESET);

        if (!getIntInput("Enter choice: ", &choice)) {
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: addMember(); break;
            case 2: listAllMembers(); break;
            case 3: searchMember(); break;
            case 4: deleteMember(); break;
            case 5: printf(YELLOW "\nReturning to Main Menu...\n" RESET); break;
            default: printf(RED "\n[ERROR] Invalid choice. Select 1-5.\n" RESET);
        }
    } while (choice != 5);
}

void transactionMenu() {
    int choice;
    do {
        printf(BOLD "\n--- TRANSACTIONS ---\n" RESET);
        printf("1. Issue Book (Lend out a book)\n");
        printf("2. Return Book (Take a book back in)\n");
        printf("3. Back to Main Menu\n");
        printf(BOLD "--------------------\n" RESET);

        if (!getIntInput("Enter choice: ", &choice)) {
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: issueBook(); break;
            case 2: returnBook(); break;
            case 3: printf(YELLOW "\nReturning to Main Menu...\n" RESET); break;
            default: printf(RED "\n[ERROR] Invalid choice. Select 1-3.\n" RESET);
        }
    } while (choice != 3);
}
