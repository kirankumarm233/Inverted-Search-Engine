/* 

DOCUMENTATION:
NAME        : Kiran Kumar M
ID          : 26012_084
START DATE  : 29/10/2026
END DATE    : 08/11/2026
DESCRIPTION : Project 1 - Inverted Search

SAMPLE INPUT AND SAMPLE OUTPUT

Sample 1: Create Database

INPUT:

./a.out file1.txt file2.txt file3.txt

Inverted Search Menu:
1. Create Database
2. Display Database
3. Search
4. Update
5. Save Database
6. Exit
Enter your choice: 1

OUTPUT: 

Info: Database created successfully

Sample 2: Display Database

INPUT:

Inverted Search Menu:
1. Create Database
2. Display Database
3. Search
4. Update
5. Save Database
6. Exit
Enter your choice: 2

OUTPUT:

INDEX           WORD            FILE COUNT
--------------------------------------------

0               Apple           2
                                file1.txt: 1
                                file3.txt: 1

0               apple           1
                                file2.txt: 1

1               banana          2
                                file1.txt: 1
                                file2.txt: 1

6               grapes          1
                                file3.txt: 1

7               hello           3
                                file1.txt: 1
                                file2.txt: 1
                                file3.txt: 1

12              mango           1
                                file1.txt: 1

14              orange          2
                                file2.txt: 1
                                file3.txt: 1

22              world           1
                                file1.txt: 1


*/

#include "Inv.h"

int main(int argc, char *argv[])
{
    Slist *headF = NULL;
    char dbfile[30] = "";
    int choice, database_created = 0; // Tracking whether database is created or updated

    // Hash table initialization
    Hash_t HT[27];
    for(int i = 0 ; i < 27; i++)
    {
        HT[i].index = i;
        HT[i].link = NULL;
    }
    
    // Validating command line arguments
    if(validate_CL_arguments(argc, argv, &headF, dbfile) == FAILURE)
    {
        printf(RED "E:" RESET "Arguments validation failed\n");
        return FAILURE;
    }

    // Displaying the list of valid input files
    print_filelist(headF);

    do {
        printf("Inverted Search Menu:\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search\n");
        printf("4. Update\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1) // validate menu input
        {
            scanf("%*s");
            choice = 0;
        }

        switch(choice) {
        
            case 1:
            {
                if(database_created == 1) // Prevent duplicate database
                {
                    printf(RED "\nE:" RESET "Database already exists. Use Update instead.\n");
                    break;
                }

                if(create_database(headF, HT) == FAILURE)
                {
                    printf(RED "E:" RESET "Database creation failed\n");
                    break;
                }

                database_created = 1;

                printf(GREEN "\nInfo: " RESET "Database created successfully\n\n");
                break;
            }
            
            case 2:
            {
                if(display_database(HT) == FAILURE)
                    break;

                break;
            }

            case 3:
            {
                if(search(HT) == FAILURE)
                {
                    printf(RED "E:" RESET "Search failed, word not found\n\n");
                    break;
                }
                break;
            }

            case 4:
            {
                if(update_database(dbfile, headF, HT) == FAILURE)
                {
                    printf(RED "E:" RESET "Update failed\n\n");
                    break;
                }

                database_created = 1;

                printf(GREEN "\nInfo: " RESET "Database updated successfully\n\n");
                break;
            }

            case 5:
            {
                if(save_database(HT) == FAILURE)
                {
                    printf(RED "E:" RESET "Failed to save the database\n");
                    break;
                }

                break;
            }

            case 6:
            {
                printf("Exiting...\n");
                break;
            }

            default:
                printf(RED "\nE:" RESET "Invalid choice. Please try again.\n");
        }

    } while(choice != 6);

    return SUCCESS;
}