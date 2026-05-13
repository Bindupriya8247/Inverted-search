#include "inverted_Search.h"



void create_database(Flist *f_head, Wlist *head[]) 
{
    while (f_head)
    {
        // read each file one after the other
        read_datafile(f_head, head, f_head->file_name);
        // move the file head to node
        f_head = f_head->link;
    }
}
// function to read the content of the file and create Wlist
Wlist *read_datafile(Flist *file, Wlist *head[], char *filename)
{
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("ERROR: Unable to open file %s\n", filename);
        return NULL;
    }

    char word[WORD_SIZE];

    while (fscanf(fptr, "%49s", word) != EOF)
    {
        int flag = 1;

        // 🔹 Convert to lowercase
        for (int i = 0; word[i]; i++)
            word[i] = tolower(word[i]);

        // 🔹 Remove punctuation
        for (int i = 0; word[i]; i++)
        {
            if (!isalnum(word[i]))
            {
                word[i] = '\0';
                break;
            }
        }

        // 🔹 Skip empty words
        if (word[0] == '\0')
            continue;

        // 🔹 Stop word filtering
        if (is_stop_word(word))
            continue;

        // 🔹 Hash index (safe)
        int index;
        if (isalpha(word[0]))
            index = tolower(word[0]) - 'a';
        else
            index = 26;

        // 🔹 Search if word exists
        Wlist *temp = head[index];

        while (temp)
        {
            if (strcmp(temp->word, word) == 0)
            {
                update_word_count(&temp, filename);
                flag = 0;
                break;
            }
            temp = temp->link;
        }

        // 🔹 Insert new word (sorted)
        if (flag == 1)
        {
            insert_sorted(&head[index], word);

            // Instead of full traversal, find directly the inserted node (not last!)
            temp = head[index];
            while (temp)
            {
                if (strcmp(temp->word, word) == 0)
                    break;
                temp = temp->link;
            }

            if (temp)
                update_word_count(&temp, filename);
        }
    }

    fclose(fptr);
}
// default taken

int update_word_count(Wlist **head, char *filename) // done
{
    // Access the actual word node
    Wlist *node = *head;

    Ltable *temp = node->Tlink;

    // Check if file already exists
    while (temp)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            // update_word_count(&temp, filename); // Recursive call to update count for the file
            temp->word_count++;
            return SUCCESS;
        }
        temp = temp->table_link;
    }

    // File not found → create new node
    Ltable *new = malloc(sizeof(struct file_record));
    if (new == NULL)
        return FAILURE;

    strcpy(new->file_name, filename);
    new->word_count = 1;
    new->table_link = node->Tlink;

    // Insert at beginning of sublist
    node->Tlink = new;
    node->file_count++; // Increment total file count for the word

    // node->file_count++;

    return SUCCESS;
}
int is_stop_word(char *word)
{
    char *stop_words[] = {
        "is", "the", "and", "a", "an", "in", "of", "to", "for", "on", NULL
    };

    for (int i = 0; stop_words[i] != NULL; i++)
    {
        if (strcmp(word, stop_words[i]) == 0)
        {
            return 1; // is stop word
        }
    }

    return 0; // not a stop word
}