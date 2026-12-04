#include "Inv.h"

int create_database(Slist *headF, Hash_t HT[])
{
    Slist *tempF = headF;
    char word[25];
    int index;

    // Traverse through each file in the file list
    while(tempF != NULL)
    {
        FILE *fp;

        // Open the current file in read mode
        if((fp = fopen(tempF->filename, "r")) == NULL)
        {
            printf(RED "E:" RESET "Failed to open %s\n", tempF->filename);
            return FAILURE;
        }

        // Read each word from the current file
        while(fscanf(fp, "%24s", word) == 1)
        {
            // Calculate the hash index based on the first character
            if(isalpha(word[0]))
                index = tolower(word[0]) - 'a';
            else
                index = 26;

            // Create a main node and subnode if the hash index is empty
            if(HT[index].link == NULL)
            {
                Mainnode_t *new_nodeM = malloc(sizeof(Mainnode_t));
                if(new_nodeM == NULL)
                {
                    printf(RED "E:" RESET "Memory allocation for Main node failed\n");
                    fclose(fp);
                    return FAILURE;
                }

                Subnode_t *new_nodeS = malloc(sizeof(Subnode_t));
                if(new_nodeS == NULL)
                {
                    printf(RED "E:" RESET "Memory allocation for Sub node failed\n");
                    free(new_nodeM);
                    fclose(fp);
                    return FAILURE;
                }

                 // Initialize the main node
                strcpy(new_nodeM->word, word);
                new_nodeM->file_count = 1;
                new_nodeM->sublink = new_nodeS;
                new_nodeM->link = NULL;

                // Initialize the subnode with the current file details
                new_nodeS->word_count = 1;
                strcpy(new_nodeS->filename, tempF->filename);
                new_nodeS->link = NULL;

                HT[index].link = new_nodeM;
            }
            else
            {
                // Traverse the main-node list at the calculated hash index
                Mainnode_t *tempM = HT[index].link;
                Mainnode_t *prevM = NULL;
                while (tempM != NULL)
                {
                    // Check whether the word already exists
                    if(strcmp(tempM->word, word) == 0)
                    {
                        Subnode_t *tempS = tempM->sublink;
                        Subnode_t *prevS = NULL;

                        // Search for the current filename in the subnode list
                        while(tempS != NULL)
                        {
                            if(strcmp(tempS->filename, tempF->filename) == 0)
                            {
                                // Increment word count if the word exists in the same file
                                tempS->word_count++;
                                break;
                            }
                            else
                            {
                                prevS = tempS;
                                tempS = tempS->link;
                            }
                        }
                        // Create a new subnode if the word occurs in another file
                        if(tempS == NULL)
                        {
                            Subnode_t *new_nodeS = malloc(sizeof(Subnode_t));
                            if(new_nodeS == NULL)
                            {
                                printf(RED "E:" RESET "Memory allocation for Sub node failed\n");
                                fclose(fp);
                                return FAILURE;
                            }

                            new_nodeS->word_count = 1;
                            strcpy(new_nodeS->filename, tempF->filename);
                            new_nodeS->link = NULL;

                            prevS->link = new_nodeS;
                            tempM->file_count++;
                        }
                        break; 
                    }
                    else
                    {
                        prevM = tempM;
                        tempM = tempM->link;
                    }
                }

                // Create a new main node if the word does not exist at this index
                if(tempM == NULL)
                {
                    Mainnode_t *new_nodeM = malloc(sizeof(Mainnode_t));
                    if(new_nodeM == NULL)
                    {
                        printf(RED "E:" RESET "Memory allocation for Main node failed\n");
                        fclose(fp);
                        return FAILURE;
                    }

                    strcpy(new_nodeM->word, word);
                    new_nodeM->file_count = 1;
                    new_nodeM->link = NULL;

                    Subnode_t *new_nodeS = malloc(sizeof(Subnode_t));
                    if(new_nodeS == NULL)
                    {
                        printf(RED "E: " RESET "Memory allocation for Sub node failed\n");
                        free(new_nodeM);
                        fclose(fp);
                        return FAILURE;
                    }

                    // Initialize the subnode and link the new main node
                    new_nodeS->word_count = 1;
                    strcpy(new_nodeS->filename, tempF->filename);
                    new_nodeS->link = NULL;

                    new_nodeM->sublink = new_nodeS;
                    prevM->link = new_nodeM;
                }
            }
        }

        fclose(fp);
        tempF = tempF->link;
    }
    
    return SUCCESS;
}