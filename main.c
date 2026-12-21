/*
 * Library Management Mini System
 * Concepts: functions, structures, pointers to structures,
 *           binary file handling, error handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define FILE_NAME    "books.dat"
#define TEMP_NAME    "temp.dat"
#define TITLE_LEN    40
#define AUTHOR_LEN   30
#define LOAN_DAYS    14
#define FINE_PER_DAY 2
 
typedef struct {
    int  id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int  issued;                /* 0 = available, 1 = issued */
    int  memberId;              /* 0 when the book is available */
} Book;
 
typedef struct {
    int   lateDays;
    float fine;
} Fine;
 
/* ---------- function prototypes ---------- */
Fine calculateFine(int daysKept);
int  bookExists(int id);
void addBook(void);
void displayAll(void);
void searchBook(void);
void issueBook(void);
void returnBook(void);
void deleteBook(void);
void printBook(const Book *b);
 
/* Fine = Rs.2 for every day kept beyond 14 days */
Fine calculateFine(int daysKept)
{
    Fine f;
    f.lateDays = (daysKept > LOAN_DAYS) ? daysKept - LOAN_DAYS : 0;
    f.fine     = (float)(f.lateDays * FINE_PER_DAY);
    return f;
}
 
int bookExists(int id)
{
    Book b;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return 0;                       /* no file yet, so no duplicates */
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
 
void printBook(const Book *b)
{
    printf("\n------------- BOOK DETAILS -------------\n");
    printf("ID      : %d\n", b->id);
    printf("Title   : %s\n", b->title);
    printf("Author  : %s\n", b->author);
    if (b->issued)
        printf("Status  : Issued to member %d\n", b->memberId);
    else
        printf("Status  : Available\n");
    printf("----------------------------------------\n");
}
 
void addBook(void)
{
    Book b;
    FILE *fp;
 
    printf("Enter book ID     : ");
    scanf("%d", &b.id);
    if (b.id <= 0) {
        printf("Error: ID must be a positive number.\n");
        return;
    }
    if (bookExists(b.id)) {
        printf("Error: ID %d already exists.\n", b.id);
        return;
    }
    printf("Enter title       : ");
    scanf("%39s", b.title);
    printf("Enter author      : ");
    scanf("%29s", b.author);
    b.issued   = 0;
    b.memberId = 0;
 
    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error: cannot open file.\n");
        return;
    }
    fwrite(&b, sizeof(Book), 1, fp);
    fclose(fp);
    printf("Book added successfully.\n");
}
 
void displayAll(void)
{
    Book b;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
 
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\n%-6s %-16s %-12s %s\n", "ID", "Title", "Author", "Status");
    printf("--------------------------------------------------\n");
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        printf("%-6d %-16s %-12s %s\n", b.id, b.title, b.author,
               b.issued ? "Issued" : "Available");
        count++;
    }
    printf("--------------------------------------------------\n");
    printf("Total books: %d\n", count);
    fclose(fp);
}
 
void searchBook(void)
{
    Book b;
    int id, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
 
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("Enter book ID to search: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) {
            printBook(&b);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found)
        printf("Book with ID %d not found.\n", id);
}
 
void issueBook(void)
{
    Book b;
    int id, member, found = 0;
    FILE *fp = fopen(FILE_NAME, "r+b");
 
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("Enter book ID to issue: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) {
            found = 1;
            if (b.issued) {
                printf("Book already issued to member %d.\n", b.memberId);
            } else {
                printf("Enter member ID: ");
                scanf("%d", &member);
                if (member <= 0) {
                    printf("Error: invalid member ID.\n");
                } else {
                    b.issued   = 1;
                    b.memberId = member;
                    fseek(fp, -(long)sizeof(Book), SEEK_CUR);
                    fwrite(&b, sizeof(Book), 1, fp);
                    printf("Book issued to member %d for %d days.\n",
                           member, LOAN_DAYS);
                }
            }
            break;
        }
    }
    fclose(fp);
    if (!found)
        printf("Book with ID %d not found.\n", id);
}
 
void returnBook(void)
{
    Book b;
    Fine f;
    int id, days, found = 0;
    FILE *fp = fopen(FILE_NAME, "r+b");
 
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("Enter book ID to return: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id) {
            found = 1;
            if (!b.issued) {
                printf("This book is not issued.\n");
            } else {
                printf("Enter number of days kept: ");
                scanf("%d", &days);
                if (days < 1) {
                    printf("Error: invalid number of days.\n");
                } else {
                    f = calculateFine(days);
                    b.issued   = 0;
                    b.memberId = 0;
                    fseek(fp, -(long)sizeof(Book), SEEK_CUR);
                    fwrite(&b, sizeof(Book), 1, fp);
                    printf("Book returned successfully.\n");
                    printf("Late days: %d   Fine: Rs.%.2f\n",
                           f.lateDays, f.fine);
                }
            }
            break;
        }
    }
    fclose(fp);
    if (!found)
        printf("Book with ID %d not found.\n", id);
}
 
void deleteBook(void)
{
    Book b;
    int id, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *tmp;
 
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    tmp = fopen(TEMP_NAME, "wb");
    if (tmp == NULL) {
        printf("Error: cannot create temporary file.\n");
        fclose(fp);
        return;
    }
    printf("Enter book ID to delete: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp) == 1) {
        if (b.id == id)
            found = 1;                   /* skip this record */
        else
            fwrite(&b, sizeof(Book), 1, tmp);
    }
    fclose(fp);
    fclose(tmp);
    if (found) {
        remove(FILE_NAME);
        rename(TEMP_NAME, FILE_NAME);
        printf("Book deleted successfully.\n");
    } else {
        remove(TEMP_NAME);
        printf("Book with ID %d not found.\n", id);
    }
}
 
int main(void)
{
    int choice;
 
    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add book\n");
        printf("2. Display all books\n");
        printf("3. Search book\n");
        printf("4. Issue book\n");
        printf("5. Return book\n");
        printf("6. Delete book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
            case 1: addBook();     break;
            case 2: displayAll();  break;
            case 3: searchBook();  break;
            case 4: issueBook();   break;
            case 5: returnBook();  break;
            case 6: deleteBook();  break;
            case 7: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);
    return 0;
}