#include "inverted_Search.h"
int update_database(Wlist *head[], Flist **f_head)
{
    char filename[FNAME_SIZE];

    printf("Enter the filename\n");
    scanf("%49s", filename);   

    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        perror("ERROR");
        return FAILURE;
    }

    // Add file to file list
    to_create_list_of_files(f_head, filename);

    char line[200];

    while (fgets(line, sizeof(line), fptr))
    {
        int index;
        char word[WORD_SIZE];
        int file_count;

        if (sscanf(line, "#%d;%[^;];%d;", &index, word, &file_count) != 3)
            continue;

        
        if (index < 0 || index > 26)
            continue;

        // 🔹 Find word node
        Wlist *temp = head[index];

        while (temp)
        {
            if (strcmp(temp->word, word) == 0)
                break;
            temp = temp->link;
        }

        // If word not found → insert sorted
        if (temp == NULL)
        {
            insert_sorted(&head[index], word);

            // find correct inserted node (not last!)
            temp = head[index];
            while (temp)
            {
                if (strcmp(temp->word, word) == 0)
                    break;
                temp = temp->link;
            }
        }

        // Parse file details
        char copy[200];
        strcpy(copy, line);

        char *token = strtok(copy, ";");
        int count = 0;

        while (token)
        {
            if (count >= 3)
            {
                char file[FNAME_SIZE];
                int word_count;

                strcpy(file, token);

                token = strtok(NULL, ";");
                if (!token)
                    break;

                word_count = atoi(token);

                // Check if file already exists
                Ltable *t = temp->Tlink;
                int exists = 0;

                while (t)
                {
                    if (strcmp(t->file_name, file) == 0)
                    {
                        exists = 1;
                        break;
                    }
                    t = t->table_link;
                }

                // 🔹 Only insert if not duplicate
                if (!exists)
                {
                    Ltable *new = malloc(sizeof(Ltable));
                    strcpy(new->file_name, file);
                    new->word_count = word_count;
                    new->table_link = temp->Tlink;

                    temp->Tlink = new;
                    temp->file_count++;
                }
            }

            token = strtok(NULL, ";");
            count++;
        }
    }

    fclose(fptr);

    printf("INFO: Database updated successfully\n");
    return SUCCESS;
}