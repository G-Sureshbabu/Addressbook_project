#include "contact.h"

int main()
{
    contact s[100];
    int option,size=0;
    loadcontact(s,&size);
    while(1)
    {
        printf("\033[1;32mSelect the option :\033[0m\n");
        printline();
        printf("\n");
        printf("%20c\t%-36s%c\n",'|',"\033[1;35m1 -> LIST ALL CONTACTS\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[1;37m2 -> SEARCH CONTACT\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[1;34m3 -> CREATE CONTACT\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[0;33m4 -> EDIT CONTACT\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[1;31m5 -> DELETE CONTACT\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[0;32m6 -> SAVE CONTACTS\033[0m",'|');
        printf("%20c\t%-36s%c\n",'|',"\033[1;36m7 -> EXIT\033[0m",'|');
        printline();
        printf("\n");
        scanf("%d",&option);
        getchar();
        switch(option)
        {
            case 1:
                listcontact(s,&size);
                break;
            case 2:
                searchcontact(s,&size);
                break;
            case 3:
                createcontact(s,&size);
                break;
            case 4:
                editcontact(s,size);
                savecontacts(s,size);
                break; 
            case 5:
                deletecontact(s,&size);
                savecontacts(s,size);
                break;
            case 6:
                savecontacts(s,size);
                break;
            case 7:
                exit(0);
                break;

        }

    }
}