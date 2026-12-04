#include "Inv.h"

int search(Hash_t HT[])
{
    char word[25];
    int index, found = 0;

    // Read the word to be searched
    printf("Enter a word to search: ");
    scanf("%24s", word);

    // Calculate the hash index based on the first character
    if(isalpha(word[0]))
        index = tolower(word[0]) - 'a';
    else    
        index = 26;

    // Check whether the calculated hash index contains any nodes
    if(HT[index].link != NULL)
    {
        Mainnode_t *tempM = HT[index].link;

        // Traverse the main-node list to find the word
        while(tempM != NULL)
        {
            if(strcmp(tempM->word, word) == 0)
            {
                found = 1;

                // Display the word and the number of files containing it
                printf("\nWord: %s is present in %d files.\n", tempM->word, tempM->file_count);
                Subnode_t *tempS = tempM->sublink;
                
                // Display filename and occurrence count for each subnode
                while(tempS != NULL)
                {
                    printf("In %s -> %d times.\n", tempS->filename, tempS->word_count);
                    tempS = tempS->link;
                }
                break;
            }
            tempM = tempM->link;
        }
    }

    printf("\n");

    // Return failure if the word is not found
    if(!found)
        return FAILURE;

    return SUCCESS;
}