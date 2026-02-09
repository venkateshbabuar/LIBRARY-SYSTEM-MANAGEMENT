#include "library.h"

int main(){
    book *hptr = NULL;
    issue *iss = NULL;
    int ch;
    char c;

    while(1){
        puts("\n____________________________________________________");
        puts("|          **** LIBRARY BOOK MENU ****             |");
        puts("| 1  : Add New Book                                |");
        puts("| 2  : Update Book Details                         |");
        puts("| 3  : Remove Book                                 |");
        puts("| 4  : Search Book                                 |");
        puts("| 5  : Print Books                                 |");
        puts("| 6  : Issue Book                                  |");
        puts("| 7  : Return Book                                 |");
        puts("| 8  : List Issued Books                           |");
        puts("| 9  : Save Books to File                          |");
        puts("| 10 : Exit                                        |");
        puts("|__________________________________________________|");

        printf("Enter choice: ");
        scanf("%d",&ch);

        switch(ch){

        case 1:
            do{
                addmiddle(&hptr);
                printf("Add more (y/n)? ");
                scanf(" %c",&c);
            }while(c=='y'||c=='Y');
            break;

        case 2:
            updatebook(&hptr);
            break;

        case 3:
            deletebook(&hptr);
            break;

        case 4:
            searchbook(&hptr);
            break;

        case 5:{
            char pchoice;
            puts("\n--------------- PRINT OPTIONS ----------------");
            puts("|a) Print Available Books                     |");
            puts("|b) Print Total Books (Including Issued)      |");
            puts("----------------------------------------------|");
            printf("Enter choice: ");
            scanf(" %c",&pchoice);

            if(pchoice=='a'||pchoice=='A')
                print_available(hptr);
            else if(pchoice=='b'||pchoice=='B')
                print_total(hptr);
            else
                puts("Invalid option!");

            break;
        }

        case 6:
            do{
                print_available(hptr);
                issuebook(&iss,&hptr);
                printf("Issue more (y/n)? ");
                scanf(" %c",&c);
            }while(c=='y'||c=='Y');
            break;

        case 7:
            returnbook(iss,&hptr);
            break;

        case 8:
            listofissuebook(iss);
            break;

        case 9:
            save(hptr);
            puts("Saved Successfully!");
            break;

        case 10:
            exit(0);

        default:
            puts("Invalid Selection!");
        }
    }
}

