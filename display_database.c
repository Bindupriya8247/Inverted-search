#include "inverted_Search.h"

void display_database(Wlist *head[])
{
    printf("\n==========================================================================\n");
    printf("%-6s %-20s %-12s %-20s %-10s\n",
           "Index", "Word", "File Count", "Filename", "Word Count");
    printf("==========================================================================\n");
    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            print_word_count(head[i], i); // pass index
        }
    }
}
// print the details
int print_word_count(Wlist *head, int index)
{
    while(head != NULL)
    {
        printf("%-6d %-20s %-12d ", index, head->word, head->file_count);

        Ltable *file_rec = head->Tlink;

        if(file_rec == NULL)
        {
            printf("%-20s %-10d\n", "NULL", 0);
        }
        else
        {
            // First file
            printf("%-20s %-10d\n", file_rec->file_name, file_rec->word_count);
            file_rec = file_rec->table_link;

            // Remaining files
            while(file_rec)
            {
                printf("%-6s %-20s %-12s %-20s %-10d\n", 
                       "", "", "", file_rec->file_name, file_rec->word_count);
                file_rec = file_rec->table_link;
            }
        }

        head = head->link;
    }

    return SUCCESS;
}