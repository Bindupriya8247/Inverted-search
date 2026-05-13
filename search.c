#include "inverted_Search.h"

int search(Wlist *head, char *word)
{
    // Check if list is empty
    if (head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }

    while (head)
    {
        if (strcmp(head->word, word) == 0)
        {
            printf("Word %s is present in %d files\n", word, head->file_count);

            Ltable *Thead = head->Tlink;

            // STEP 1: Find max occurrence
            int max = 0;
            Ltable *temp = Thead;

            while (temp)
            {
                if (temp->word_count > max)
                    max = temp->word_count;
                temp = temp->table_link;
            }

            // STEP 2: Print most relevant files
            printf("\nMost relevant file(s):\n");
            temp = Thead;

            while (temp)
            {
                if (temp->word_count == max)
                    printf("In file %s %d\n", temp->file_name, temp->word_count);
                temp = temp->table_link;
            }

            //  STEP 3: Print remaining files
            printf("\nOther files:\n");
            temp = Thead;

            while (temp)
            {
                if (temp->word_count != max)
                    printf("In file %s %d\n", temp->file_name, temp->word_count);
                temp = temp->table_link;
            }

            printf("\n");
            return SUCCESS;
        }

        head = head->link;
    }

    printf("Search word %s not found\n", word);
    return FAILURE;
}