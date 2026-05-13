#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>

//defining macros
#define FAILURE   -1
#define SUCCESS    0
#define FNAME_SIZE 50
#define WORD_SIZE 50
#define FILE_EMPTY -2
#define FILE_NOTAVAILABLE -3
#define REPEATATION -4
#define PROCESS_TERMINATION 1

//Structure for file list
typedef char data_t;

//Word level node

typedef struct file_info
{
	data_t file_name[FNAME_SIZE];
	struct file_info *link;
}Flist;

//Structure for link table
typedef struct file_record
{
	int word_count;
	data_t file_name[FNAME_SIZE];
	struct file_record *table_link;
}Ltable;

//structure to store word count
typedef struct word_entry
{
	int file_count;
	data_t word[WORD_SIZE];
	Ltable *Tlink;
	struct word_entry *link;
}Wlist;

int to_create_list_of_files(Flist **f_head, char *name); //done

void create_database(Flist *f_head, Wlist *head[]); //done

// read contents of a file
Wlist * read_datafile(Flist *file, Wlist *head[], char *filename); //done

// create word_list
// int insert_at_last(Wlist **head, data_t *data); //done

// // update linktable
// int update_link_table(Wlist *head[]); //done
int insert_sorted(Wlist **head, char *word);

int is_stop_word(char *word);

// update word count
int update_word_count(Wlist ** head, char * file_name); //done

// print_word_count
int print_word_count(Wlist *head,int index); //done

//searching a word
int search( Wlist *head, char *word); //done

//display 
void display_database( Wlist *head[]); //done

//save_databse
int save_database( Wlist *head[]); //Done

//write in to file
void write_databasefile(Wlist *head, FILE *databasefile, int index); //done

//update 
int update_database( Wlist *head[], Flist **f_head); //done

int isFileEmpty(char *filename); //done

void file_validation_n_file_list(Flist **f_head, char *argv[]); //done

int hash_function(const char *word);

int isfileexist(char *filename);


#endif

