#include "Inv.h"

int display_database(Hash_t HT[])
{
    int empty = 1;

    // Check whether the hash table is empty
    for(int index = 0; index < 27; index++)
    {
        if(HT[index].link != NULL)
        {
            empty = 0;
            break;
        }
    }

    // Return failure if the database is empty
    if(empty == 1)
    {
        printf(RED "\nE:" RESET "Database is empty. Please create the database first.\n\n");
        return FAILURE;
    }

    // Display the database table heading
    printf("\n\nINDEX\t\tWORD\t\tFILE COUNT\n");
    printf("--------------------------------------------\n\n");

    // Traverse all 27 hash table entries
    for(int index = 0; index < 27; index++)
    {
        if(HT[index].link != NULL)
        {
            Mainnode_t *tempM = HT[index].link; 

            // Traverse the main-node list at the current index
            while(tempM != NULL)
            {
                printf("%d\t\t%s\t\t%d\n", index, tempM->word, tempM->file_count);
                Subnode_t *tempS = tempM->sublink;

                // Display filename and word count for each subnode
                while(tempS != NULL)
                {
                    printf("\t\t\t\t%s: %d\n", tempS->filename, tempS->word_count);
                    tempS = tempS->link;
                }
                printf("\n");
                tempM = tempM->link;
            }
        }
    }

    return SUCCESS;
}