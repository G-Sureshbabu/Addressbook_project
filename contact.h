#ifndef CONTACT_H
#define CONTACT_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
typedef struct  
{
    char name[50];
    char mobile[20];
    char email[50];
}contact;

void loadcontact(contact *s,int *size);
void listcontact(contact *s,int *size);
int searchcontact(contact *s,int *size);
void deletecontact(contact *s,int *size);
void createcontact(contact *s,int *size);
void editcontact(contact *s,int size);
void savecontacts(contact *s,int size);
int validatemobile(char *mobile);
int validateemail(contact *s,char *mail,int *size);
int validatename(char *name);
int validatemobilealready(contact *str,char *mobile);
int validatenamealready(contact *str,char *name,int *size);
void printline();

#endif
