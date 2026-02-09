#include "library.h"
#include <stdio.h>   // for debug prints
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ================= GLOBALS ===================
int number = 101;             // next new ID if no free ID available
int user_autoid = 1001;       // user ID generator

int free_ids[1000];           // store deleted IDs
int free_top = -1;            // index of last free ID (-1 = empty)

// ================= DATE FUNCTIONS ===================

int mdays(int month, int year) {
    int m[] = {31,29,31,30,31,30,31,31,30,31,30,31};
    if(month == 2){
        int leap = (year%400 == 0) || (year%100 != 0 && year%4 == 0);
        return leap ? 29 : 28;
    }
    return m[month-1];
}

void get_today(int *y,int *m,int *d){
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    *y = tm->tm_year + 1900;
    *m = tm->tm_mon + 1;
    *d = tm->tm_mday;
}

int make_date_int(int y,int m,int d){
    return y*10000 + m*100 + d;
}

void add_days(int *y,int *m,int *d,int days){
    while(days--){
        (*d)++;
        if(*d > mdays(*m,*y)){
            *d = 1;
            (*m)++;
            if(*m > 12){
                *m = 1;
                (*y)++;
            }
        }
    }
}

int date_diff(int d1,int d2){
    int y1=d1/10000, m1=(d1/100)%100, dd1=d1%100;
    int y2=d2/10000, m2=(d2/100)%100, dd2=d2%100;
    int total1=y1*365 + m1*30 + dd1;
    int total2=y2*365 + m2*30 + dd2;
    return total2-total1;
}

// ================= FREE-ID DEBUG HELPER ===================

void print_free_ids() {
    if(free_top < 0) {
        printf("[free_ids] EMPTY\n");
        return;
    }
    printf("[free_ids] ");
    for(int i=0;i<=free_top;i++){
        if(i) printf(", ");
        printf("%d", free_ids[i]);
    }
    printf("\n");
}

// ================= BOOK ID REUSE SYSTEM ===================

// store deleted ID in free list (avoid duplicates)
void store_free_id(int id){
    // do not store duplicate IDs
    for(int i=0;i<=free_top;i++){
        if(free_ids[i] == id) {
            // already present
            //printf("[store_free_id] id %d already in free list\n", id);
            return;
        }
    }
    free_ids[++free_top] = id;
    // keep list unsorted; get_next_bookid picks smallest
    printf("[store_free_id] stored %d (free_top=%d)\n", id, free_top);
    print_free_ids();
}

// get smallest free ID or new ID
int get_next_bookid(){
    if(free_top >= 0){
        // find smallest free id
        int min = free_ids[0];
        int pos = 0;
        for(int i = 1; i <= free_top; i++){
            if(free_ids[i] < min){
                min = free_ids[i];
                pos = i;
            }
        }

        // remove the used ID from free list by shifting left
        for(int i = pos; i < free_top; i++)
            free_ids[i] = free_ids[i+1];
        free_top--;

        printf("[get_next_bookid] reusing ID %d (free_top=%d)\n", min, free_top);
        print_free_ids();
        return min;
    }

    // no free ID -> use next number
    printf("[get_next_bookid] using new ID %d\n", number);
    return number++;
}

// ================= ADD BOOK ===================

void addmiddle(book **ptr){
    book *temp = (book*)malloc(sizeof(book));
    if(!temp){
        puts("Memory allocation failed.");
        return;
    }

    printf("Enter Book Name: ");
    scanf(" %[^\n]s", temp->bookname);

    printf("Enter Author Name: ");
    scanf(" %[^\n]s", temp->bookauthor);

    printf("Enter Quantity: ");
    scanf("%d", &temp->bookqty);

    temp->originalqty = temp->bookqty;
    temp->bookid = get_next_bookid();   
    temp->next = NULL;

    if(*ptr == NULL || temp->bookid < (*ptr)->bookid){
        temp->next = *ptr;
        *ptr = temp;
    } else {
        book *last = *ptr;
        while(last->next && temp->bookid > last->next->bookid)
            last = last->next;
        temp->next = last->next;
        last->next = temp;
    }

}

// ================= PRINT AVAILABLE ===================

void print_available(book *ptr){
    puts("\n__________________________________________________________________________");
    puts("|BOOKID|          BOOKNAME             |      BOOKAUTHOR      | AVAILABLE |");
    puts("|_________________________________________________________________________|");

    while(ptr){
        printf("| %4d | %-28s | %-20s | %-9d |\n",
            ptr->bookid, ptr->bookname, ptr->bookauthor, ptr->bookqty);
        ptr = ptr->next;
    }

    puts("|_________________________________________________________________________|\n");
}

// ================= PRINT TOTAL ===================

void print_total(book *ptr){
    puts("\n__________________________________________________________________________");
    puts("|BOOKID|          BOOKNAME             |      BOOKAUTHOR      |   TOTAL   |");
    puts("|_________________________________________________________________________|");

    while(ptr){
        printf("| %4d | %-28s | %-20s | %-9d |\n",
            ptr->bookid, ptr->bookname, ptr->bookauthor, ptr->originalqty);
        ptr = ptr->next;
    }

    puts("|_________________________________________________________________________|\n");
}

// ================= SAVE BOOKS ===================

void save(book *ptr){
    FILE *fp = fopen("Totalbooks.txt", "w");
    if(!fp){
        puts("Error opening file!");
        return;
    }

    fprintf(fp,"BOOKID,BOOKNAME,AUTHOR,AVAILABLE,TOTAL\n");
    while(ptr){
        fprintf(fp,"%d,%s,%s,%d,%d\n",
            ptr->bookid, ptr->bookname, ptr->bookauthor, ptr->bookqty, ptr->originalqty);
        ptr = ptr->next;
    }

    fclose(fp);
    puts("Books Saved.");
}

// ================= SEARCH BOOK ===================

book* searchbookid(book *ptr,int id){
    while(ptr){
        if(ptr->bookid == id) return ptr;
        ptr = ptr->next;
    }
    return NULL;
}

book* searchbookname(book *ptr,char *name){
    while(ptr){
        if(strcmp(ptr->bookname, name) == 0) return ptr;
        ptr = ptr->next;
    }
    return NULL;
}

void searchbook(book **ptr){
    char s;
      puts("____________________________");
    puts("|   i : Search by ID       |");
    puts("|   n : Search by Book Name|");
    puts("|__________________________|");

    scanf(" %c", &s);

    book *temp = NULL;

    if(s=='i' || s=='I'){
        int id;
        printf("Enter Book ID: ");
        scanf("%d",&id);
        temp = searchbookid(*ptr, id);
    } else {
        char nm[50];
        printf("Enter Book Name: ");
        scanf(" %[^\n]s", nm);
        temp = searchbookname(*ptr, nm);
    }

    if(!temp){
        puts("Book Not Found!");
        return;
    }

    puts("\n____________________________________________");
    puts("| BOOK SEARCH RESULT                        |");
    puts("|___________________________________________|");
    printf("| ID       : %d\n", temp->bookid);
    printf("| Name     : %s\n", temp->bookname);
    printf("| Author   : %s\n", temp->bookauthor);
    printf("| Available: %d\n", temp->bookqty);
    printf("| Total    : %d\n", temp->originalqty);
    puts("|___________________________________________|\n");
}

// ================= UPDATE BOOK ===================

void updatebook(book **ptr){
    char c;
    puts("____________________________");
    puts("|   i : Update by ID       |");
    puts("|   n : Update by Name     |");
    puts("|__________________________|");
    
    scanf(" %c", &c);

    book *found = NULL;

    if(c=='i'||c=='I'){
        int id;
        printf("Enter Book ID: ");
        scanf("%d",&id);
        found = searchbookid(*ptr, id);
    } else {
        char nm[50];
        printf("Enter Book Name: ");
        scanf(" %[^\n]s", nm);
        found = searchbookname(*ptr, nm);
    }

    if(!found){
        puts("Book Not Found!");
        return;
    }

    printf("a) Update Book Name\n");
    printf("b) Update Author Name\n");
    printf("c) Update Quantity\n");
    printf("d) Update All\n");
    printf("Enter choice: ");

    char op;
    scanf(" %c",&op);

    if(op=='a'){
        printf("Enter new name: ");
        scanf(" %[^\n]s", found->bookname);
    }
    else if(op=='b'){
        printf("Enter new author: ");
        scanf(" %[^\n]s", found->bookauthor);
    }
    else if(op=='c'){
        int q;
        printf("Enter new qty: ");
        scanf("%d",&q);
        found->bookqty = q;
        found->originalqty = q;
    }
    else if(op=='d'){
        printf("Enter new name: ");
        scanf(" %[^\n]s", found->bookname);
        printf("Enter new author: ");
        scanf(" %[^\n]s", found->bookauthor);
        printf("Enter new qty: ");
        scanf("%d",&found->bookqty);
        found->originalqty = found->bookqty;
    }

    puts("Book Updated!");
}

// ================= DELETE BOOK ===================

void deletebook(book **ptr){
    int id;
    printf("Enter Book ID to delete: ");
    scanf("%d",&id);

    book *temp = *ptr, *prev=NULL;

    while(temp){
        if(temp->bookid == id){
            if(prev == NULL)
                *ptr = temp->next;
            else
                prev->next = temp->next;

            // store ID for reuse
            store_free_id(id);
            free(temp);

            puts("Book Deleted!");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    puts("Book Not Found!");
}

// ================= ISSUE BOOK ===================

void issuebook(issue **ptr,book **bptr){
    issue *temp = (issue*)malloc(sizeof(issue));
    if(!temp){
        puts("Memory allocation failed.");
        return;
    }

    temp->userid = user_autoid++;
    printf("Generated User ID = %d\n", temp->userid);

    printf("Enter User Name: ");
    scanf(" %[^\n]s", temp->username);

    int id; // declare before label

again:
    printf("Enter Book ID: ");
    scanf("%d",&id);

    book *bk = searchbookid(*bptr,id);

    if(!bk){
        puts("Book Not Found! Try again.");
        goto again;
    }

    printf("Enter Quantity to Issue: ");
    scanf("%d",&temp->bookqty);

    if(temp->bookqty > bk->bookqty){
        puts("Not enough copies!");
        free(temp);
        return;
    }

    strcpy(temp->bookname, bk->bookname);
    temp->bookid = bk->bookid;

    bk->bookqty -= temp->bookqty;

    int y,m,d;
    get_today(&y,&m,&d);
    temp->issuedate = make_date_int(y,m,d);

    int y2=y,m2=m,d2=d;
    add_days(&y2,&m2,&d2,7);
    temp->duedate = make_date_int(y2,m2,d2);

    temp->returndate = 0;
    temp->status = 0;
    temp->next = NULL;

    if(*ptr == NULL)
        *ptr = temp;
    else{
        issue *last = *ptr;
        while(last->next) last = last->next;
        last->next = temp;
    }

    puts("Book Issued Successfully!");
}

// ================= RETURN BOOK ===================

void returnbook(issue *ptr,book **bptr){
    int id;
    printf("Enter User ID: ");
    scanf("%d",&id);

    while(ptr && ptr->userid != id)
        ptr = ptr->next;

    if(!ptr){
        puts("Record Not Found!");
        return;
    }

    if(ptr->status == 1){
        puts("Book Already Returned!");
        return;
    }

    int y,m,d;
    get_today(&y,&m,&d);
    ptr->returndate = make_date_int(y,m,d);
    ptr->status = 1;

    book *b = searchbookid(*bptr, ptr->bookid);
    if(b) b->bookqty += ptr->bookqty;

    int delay = date_diff(ptr->duedate, ptr->returndate);
    int fine = (delay>0) ? delay*10 : 0;

    printf("Return Completed! Fine = %d\n", fine);
}

// ================= LIST ISSUED BOOKS ===================

void listofissuebook(issue *ptr){
    puts("\n_____________________________________________________________________________________________");
    puts("|USERID|USERNAME        |BOOKID|BOOKNAME                     |QTY|ISSUED   |DUEDATE  |STATUS|");
    puts("|____________________________________________________________________________________________|");

    while(ptr){
        printf("| %4d | %-14s | %4d | %-27s | %3d | %8d | %8d | ",
            ptr->userid, ptr->username, ptr->bookid,
            ptr->bookname, ptr->bookqty,
            ptr->issuedate, ptr->duedate);

        if(ptr->status == 0)
            printf("Issued  |\n");
        else
            printf("Returned|\n");

        ptr = ptr->next;
    }

    puts("|____________________________________________________________________________________________|\n");
}

