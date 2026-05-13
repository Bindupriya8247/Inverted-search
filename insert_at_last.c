#include "inverted_Search.h"
extern char *fname;

int insert_sorted(Wlist **head, char *word)
{
    Wlist *new = malloc(sizeof(Wlist));
    if (new == NULL)
        return FAILURE;

    strcpy(new->word, word);
    new->file_count = 0;
    new->Tlink = NULL;
    new->link = NULL;

    // Case 1: Insert at beginning
    if (*head == NULL || strcmp(word, (*head)->word) < 0)
    {
        new->link = *head;
        *head = new;
        return SUCCESS;
    }

    // Case 2: Insert in middle or end
    Wlist *temp = *head;

    while (temp->link && strcmp(word, temp->link->word) > 0)
    {
        temp = temp->link;
    }

    new->link = temp->link;
    temp->link = new;

    return SUCCESS;
}
