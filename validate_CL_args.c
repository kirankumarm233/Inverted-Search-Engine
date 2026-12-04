#include "Inv.h"

int validate_CL_arguments(int argc, char *argv[], Slist **headF, char *dbfile)
{
    int i = 0;
    int count = 0;

    if(argc < 2)
        {
            printf(RED "E:" RESET "Invalid number of arguments\n");
            return FAILURE;
        }

    // Validate each command line argument
    for(i = 1; i < argc; i++)
    {
        printf(GREEN "Info: " RESET "Validating %s...\n", argv[i]);

        // Extract and validate the file extension
        char *extn = strrchr(argv[i], '.');

        if(extn == NULL || strcmp(extn, ".txt") != 0)
        {
            printf(RED "E:" RESET "Invalid file extension (The file extension should be '.txt' only)\n");
            continue;
        }
        
        FILE *fp;

        // Check whether the file exists and can be opened
        if((fp = fopen(argv[i], "r")) == NULL)
        {
            printf(RED "E:" RESET "File not found\n");
            continue;
        }

        // Identify a backup database file using its starting character
        char ch = fgetc(fp);

        if(ch == '#')
        {
            strcpy(dbfile, argv[i]);
            fclose(fp);
            continue;
        }

        // Check whether the input file is empty
        rewind(fp);
        fseek(fp, 0, SEEK_END);
        long size = ftell(fp);
        if(size == 0)
        {
            printf(RED "E:" RESET "File contents are empty\n");
            fclose(fp);
            continue;
        }
        fclose(fp);

        // Check whether the file is already present in the file list
        Slist *temp = *headF;
        int duplicate = 0;
        while (temp!= NULL)
        {
            if(strcmp(temp->filename, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }
                temp = temp->link;
        }

        // Insert the file if it is not a duplicate
        if(!duplicate)
        {
            if(insert_last(headF, argv[i]) == FAILURE)
            {
                printf(RED "E:" RESET "File insertion failed\n");
                return FAILURE;
            }
            count++;
        }
        else
        {
            printf(RED "E:" RESET "File already exists in the list\n");
            continue;
        }
    }
    printf("\n");

    // Ensure at least one valid input file is available
    if(!count)
        return FAILURE;

    return SUCCESS;
}