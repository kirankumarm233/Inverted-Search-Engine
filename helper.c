#include "Inv.h"

int insert_last(Slist **head, char *filename)
{
    // Allocate memory for a new file-list node
    Slist *new_node = malloc(sizeof(Slist));
    if(new_node == NULL)
    {
        printf(RED "E:" RESET "Node creation failed\n");
        return FAILURE;
    }

    // Initialize the new node with filename and NULL link
    strcpy(new_node->filename, filename);
    new_node->link = NULL;

    // Insert the node as the first node if the list is empty
    if(*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

     // Traverse to the last node of the list
    Slist *temp = *head;
    while(temp->link != NULL)
        temp = temp->link;

    // Link the new node at the end of the list
    temp->link = new_node;

    return SUCCESS;
}

void print_filelist(Slist *head)
{
    // Check whether the file list is empty
    if(head == NULL)
    {
        printf(RED "E:" RESET "File list is empty\n");
        return;
    }

    int i = 1;
    printf("File list:\n");

    // Traverse and display all filenames with their positions
    while(head != NULL)
    {
        printf("%d) %s\n", i++, head->filename);
        head = head->link;
    }
    printf("\n");
}

int update_list(char *dbfile, Slist **head2)
{
    FILE *fp;

    // Open the backup database file in read mode
    if((fp = fopen(dbfile, "r")) == NULL)
    {
        printf(RED "E:" RESET "Database file not found\n");
        return FAILURE;
    }

    int index, file_count, word_count, status;
    char word[25], filename[30];

    // Read each word record from the backup database
    while(1)
    {
        status = fscanf(fp, "#%d;%24[^;];%d;", &index, word, &file_count);

        if(status == EOF)
            break;

        // Validate the hash index and file count
        if(status != 3 || index < 0 || index >= 27 || file_count <= 0)
        {
            fclose(fp);
            return FAILURE;
        }

        // Read the filename and word count of each subnode
        for(int i = 0; i < file_count; i++)
        {
            if(fscanf(fp, "%d;%29[^;];", &word_count, filename) != 2)
            {
                fclose(fp);
                return FAILURE;
            }

            // Check whether the filename is already present in the list
            Slist *temp = *head2;
            int duplicate = 0;

            while(temp != NULL)
            {
                if(strcmp(temp->filename, filename) == 0)
                {
                    duplicate = 1;
                    break;
                }
                temp = temp->link;
            }

            // Insert the filename if it is not already present
            if(!duplicate)
            {
                if(insert_last(head2, filename) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
        }

        // Validate the end of the current database record
        if(fgetc(fp) != '#')
        {
            fclose(fp);
            return FAILURE;
        }

        fscanf(fp, " ");
    }

    fclose(fp);

    return SUCCESS;
}
