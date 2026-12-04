
#include "Inv.h"

int update_database(char *dbfile, Slist *headF, Hash_t HT[])
{
    // Check whether a backup database file is available
    if(strcmp(dbfile, "") == 0)
    {
        printf(RED "\nE:" RESET "No database file available for updating\n");
        return FAILURE;
    }

    Slist *head2 = NULL;
    Slist *headNew = NULL;

    // Extract filenames from the backup database
    if(update_list(dbfile, &head2) == FAILURE)
        return FAILURE;

    for(int i = 0; i < 27; i++)
    {
        Mainnode_t *tempM = HT[i].link;

        // Free all subnodes of the current main node
        while(tempM != NULL)
        {
            Subnode_t *tempS = tempM->sublink;

            while(tempS != NULL)
            {
                Subnode_t *temp = tempS;
                tempS = tempS->link;
                free(temp);
            }

            // Free the current main node
            Mainnode_t *temp = tempM;
            tempM = tempM->link;
            free(temp);
        }

        HT[i].link = NULL;
    }

    // Recreate the database using files obtained from the backup
    if(create_database(head2, HT) == FAILURE)
        return FAILURE;

    Slist *tempF = headF;

    // Compare the input file list with the backup file list
    while(tempF != NULL)
    {
        int found = 0;
        Slist *temp2 = head2;

        // Check whether the current input file is already present in the backup
        while(temp2 != NULL)
        {
            if(strcmp(tempF->filename, temp2->filename) == 0)
            {
                found = 1;
                break;
            }

            temp2 = temp2->link;
        }

        // Add files that are not present in the backup to the new file list
        if(found == 0)
        {
            if(insert_last(&headNew, tempF->filename) == FAILURE)
                return FAILURE;
        }

        tempF = tempF->link;
    }

    // Add the newly supplied files to the reconstructed database
    if(headNew != NULL)
    {
        if(create_database(headNew, HT) == FAILURE)
            return FAILURE;
    }

    // Free the temporary backup file list
    while(head2 != NULL)
    {
        Slist *temp = head2;
        head2 = head2->link;
        free(temp);
    }

     // Free the temporary list containing newly added files
    while(headNew != NULL)
    {
        Slist *temp = headNew;
        headNew = headNew->link;
        free(temp);
    }

    return SUCCESS;
}
