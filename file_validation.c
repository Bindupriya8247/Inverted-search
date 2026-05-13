#include "inverted_Search.h"

/* Validate files and create file linked list */
void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1;
    int empty;

    while (argv[i] != NULL)
    {
        printf("Checking file: %s\n", argv[i]);  

        empty = isFileEmpty(argv[i]);

        if (empty == FILE_NOTAVAILABLE)
        {
            printf("File: %s is not available\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
        }
        else if (empty == FILE_EMPTY)
        {
            printf("File: %s is empty\n", argv[i]);
            printf("Hence we are not adding that file into file linked list\n");
        }
        else if (empty == SUCCESS)
        {
            int ret_val = to_create_list_of_files(f_head, argv[i]);

            if (ret_val == SUCCESS)
            {
                printf("Successfully inserted %s into file linked list\n", argv[i]);
            }
            else if (ret_val == REPEATATION)
            {
                printf("WARNING: File %s is duplicate. Not added\n", argv[i]);
            }
            else
            {
                printf("ERROR: Unable to insert %s\n", argv[i]);
            }
        }

        i++;
    }
}

int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        perror("ERROR opening file");   
        return FILE_NOTAVAILABLE;
    }

    // Move file pointer to end
    fseek(fptr, 0, SEEK_END);

    long size = ftell(fptr);

    if (size == 0)
    {
        fclose(fptr);
        return FILE_EMPTY;
    }

    fclose(fptr);
    return SUCCESS;
}

int to_create_list_of_files(Flist **f_head, char *filename)
{
    // Step 1: Check duplicate
    Flist *temp = *f_head;

    while (temp != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            return REPEATATION;
        }
        temp = temp->link;
    }

    // Step 2: Create new node
    Flist *new = malloc(sizeof(Flist));
    if (new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->file_name, filename);
    new->link = NULL;

    // Step 3: Insert at last
    if (*f_head == NULL)
    {
        *f_head = new;
    }
    else
    {
        temp = *f_head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new;
    }

    return SUCCESS;
}