#include "inverted_Search.h"
int save_database(Wlist *head[])
{
    char file_name[FNAME_SIZE];

    printf("Enter the filename: ");
    scanf("%49s", file_name);   

    FILE *fptr = fopen(file_name, "w");
    if (fptr == NULL)
    {
        printf("ERROR: %s file not able to open\n", file_name);
        return FAILURE;
    }

    int data_found = 0;

    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            write_databasefile(head[i], fptr, i);
            data_found = 1;
        }
    }

    if (!data_found)
    {
        printf("WARNING: Database is empty. No data to save.\n");
        fclose(fptr);
        remove(file_name);   // optional improvement
        return FAILURE;
    }

    fclose(fptr);

    printf("INFO: Database saved successfully\n");
    return SUCCESS;
}
void write_databasefile(Wlist *head, FILE *datafile, int index)
{
    // 5. TODO
    // #index: [word]:[file_count]:filename:[wordcount]

    while (head)
    {
        // Print index, word, file_count
        fprintf(datafile, "#%d;%s;%d;", index, head->word, head->file_count);

        Ltable *temp = head->Tlink;

        // Traverse file list
        while (temp)
        {
            fprintf(datafile, "%s;%d;", temp->file_name, temp->word_count);
            temp = temp->table_link;
        }

        fprintf(datafile, "#\n");

        head = head->link;
    }
}