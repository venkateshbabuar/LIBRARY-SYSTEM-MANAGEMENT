#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ======================= BOOK STRUCT =======================
typedef struct st {
    int bookid;
    char bookname[50];
    char bookauthor[30];
    int bookqty;        // available
    int originalqty;    // total
    struct st *next;
} book;

// ======================= ISSUE STRUCT =======================
typedef struct Issue {
    int userid;
    char username[30];
    int bookid;
    char bookname[50];
    int bookqty;
    int issuedate;
    int duedate;
    int returndate;
    int status;      // 0 = issued, 1 = returned
    struct Issue *next;
} issue;

// Global counters
extern int number;        // book ID generator
extern int user_autoid;   // user ID generator

// ========== Book Functions ==========
void addmiddle(book **);
void print_available(book *);
void print_total(book *);
void save(book *);
void deletebook(book **);
void updatebook(book **);

void searchbook(book **);
book* searchbookid(book *, int);
book* searchbookname(book *, char *);

// ========== Issue Functions ==========
void issuebook(issue **, book **);
void returnbook(issue *, book **);
void listofissuebook(issue *);

// ========== Date Functions ==========
int mdays(int, int);
void get_today(int *, int *, int *);
void add_days(int *, int *, int *, int);
int make_date_int(int, int, int);
int date_diff(int, int);

#endif

