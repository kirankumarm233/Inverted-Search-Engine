#include "Inv.h"

int save_database(Hash_t HT[])
{
    char filename[30];

     // Read the filename in which the database should be saved
    printf("Enter the filename: ");
    scanf("%29s", filename);

    printf(GREEN "Info: " RESET "Validating %s...\n", filename);
    
    // Validate the file extension
    char *extn = strrchr(filename, '.');

    if(extn == NULL || strcmp(extn, ".txt") != 0)
    {
        printf(RED "E:" RESET "Invalid file extension (The file extension should be '.txt' only)\n");
        return FAILURE;
    }

    FILE *fp;

     // Open the file in write mode
    if((fp = fopen(filename, "w")) == NULL)
    {
        printf(RED "E:" RESET "File opening failed\n");
        return FAILURE;
    }

    // Traverse all 27 hash table entries
    for(int index = 0; index < 27; index++)
    {
        if(HT[index].link != NULL)
        {
            Mainnode_t *tempM = HT[index].link;

            // Traverse the main-node list at the current index
            while(tempM != NULL)
            {
                // Write the hash index, word and file count
                fprintf(fp,"#%d;%s;%d;", index, tempM->word, tempM->file_count);
                Subnode_t *tempS = tempM->sublink;

                // Write the word count and filename of each subnode
                while(tempS != NULL)
                {
                    fprintf(fp, "%d;%s;", tempS->word_count, tempS->filename);
                    tempS = tempS->link;
                }
                // Mark the end of the current word record
                fprintf(fp, "#\n");
                tempM = tempM->link;
            }
        }
    }
    fclose(fp);
    printf(GREEN "\nInfo: " RESET "Database saved to the file %s successfully\n\n", filename);
    return SUCCESS;
}