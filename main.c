#include "inverted_Search.h"

int main(int argc, char *argv[])
{
    system("clear"); // clears the screen from previous execution

    // Validation CLA
    if (argc <= 1)
    {
        printf("Enter the valid number of arguments\n");
        printf("./Slist.exe file1.txt file2.txt....\n");
        return FAILURE;
    }
    // create file linked list   
    Flist *f_head = NULL;
    // Declare a head pointer
    Wlist *head[27] = {NULL};

    int choice;

    // validation of CLA (avaialability, content, repeatition)
    file_validation_n_file_list(&f_head, argv); //Done

    if (f_head == NULL)
    {
        printf("WARNING: No files are added to the file Linked List ");
        printf("Hence the process is terminated\n");
        return PROCESS_TERMINATION;
    }
    

    while (1)
    {
        printf("\n===== MENU =====\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Update Database\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: \n-> ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            create_database(f_head, head);
            printf("INFO: Database created successfully\n");
            break;
        case 2:
            display_database(head);
            break;
        case 3:
            update_database(head, &f_head);
            create_database(f_head, head);
            break;
        case 4:
        {
            char word[WORD_SIZE];
            printf("Enter the word to search: \n-> ");
            scanf("%s", word);

            //Convert to lowercase
            for(int i = 0; word[i]; i++)
                word[i] = tolower(word[i]);

            int index;

            if (isalpha(word[0]))
                index = tolower(word[0]) - 'a';
            else
                index = 26;

            search(head[index], word);
            break;
        }
            
        case 5:
            save_database(head);
            printf("INFO: Database saved successfully\n");
            break;
        
        case 6:
            printf("Exiting program...\n");
            return SUCCESS;

        default:
            printf("ERROR: Invalid Choice\n");
        }
    }

    return 0;
}
