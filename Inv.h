#ifndef Inv_H
#define Inv_H

#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define SUCCESS 0
#define FAILURE -1
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

typedef struct node
{
    char filename[30];
    struct node *link;
} Slist;

typedef struct subnode
{
    int word_count;
    char filename[30];
    struct subnode *link;
} Subnode_t;

typedef struct mainnode
{
    char word[25];
    int file_count;
    Subnode_t *sublink;
    struct mainnode *link;
} Mainnode_t;

typedef struct hash
{
    int index;
    Mainnode_t *link;
} Hash_t;

int validate_CL_arguments(int argc, char *argv[], Slist **headF, char *dbfile);
int insert_last(Slist **head, char *filename);
void print_filelist(Slist *head);
int update_list(char *dbfile, Slist **head2);

int create_database(Slist *headF, Hash_t HT[]);
int display_database(Hash_t HT[]);
int search(Hash_t HT[]);
int save_database(Hash_t HT[]);
int update_database(char *dbfile, Slist *headF, Hash_t HT[]);

#endif