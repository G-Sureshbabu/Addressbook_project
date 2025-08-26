#include "contact.h"

void loadcontact(contact *s,int *size)
{
    FILE *fp = fopen("data.csv","r");
    if(fp==NULL)
    {
        printf("File does not exist\n");
    }
    else
    {
        fscanf(fp,"#%d#\n",size);
        for(int i=0;i<*size;i++){
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",s[i].name,s[i].mobile,s[i].email);
        }
        fclose(fp);
    }
}
void listcontact(contact *s,int *size)
{
    for(int i=0;i<*size;i++)
    {
        printf("\t\t   Name : %s,Mobile : %s,Email : %s\n",s[i].name,s[i].mobile,s[i].email);
       
    }
    
}
int searchcontact(contact *s,int *size)
{
    int count=0,flag=0;
    int i;
    char str[20];
    l1:printf("Enter the specific student name:\n");
    //getchar();
    scanf("%[^\n]",str);
    getchar();
    int res = validatename(str);
    if(res==0)
    {
        goto l1;
    }
    for(i=0;i<*size;i++)//it is for name
    {
        if(!strcmp(str,s[i].name))
        {
            count++;
        }
    }
    if(count>1)
    {
        char num[11];
        printf("\t\t\t\033[1;32mEntered name is having multiple contacts\033[0m\n");
        l2:printf("Enter the phone number of the person : \n");
        scanf("%[^\n]",num);
        getchar();
        int res1 = validatemobile(num);
        if(res1==1)
        {
            goto l2;
        }
        for(int j=0;j<*size;j++)
        {
            int res = strcmp(num,s[j].mobile);
            if(res==0)
            {
                printf("\t\t\t---------------------------------------------\n");
                printf("%25c%45s%10c\n",'|',"\033[1;32mEntered name  found! \033[0m",'|');
                printf("\t\t\t---------------------------------------------\n");
                printf("-------------------------------------------------------------------------------\n");
                printf("  name : %s,mobile : %s,email : %s\n",s[j].name,s[j].mobile,s[j].email);
                printf("-------------------------------------------------------------------------------\n");
                return j;
                break;
            }
        }
        
    }
    if(count==1)
    {
    
        for(i=0;i<*size;i++)
        {
        
            if(!strcmp(str,s[i].name))
            {
                printf("\t\t\t---------------------------------------------\n");
                printf("%25c%45s%10c\n",'|',"\033[1;32mEntered name  found! \033[0m",'|');
                printf("\t\t\t---------------------------------------------\n");
                printf("-------------------------------------------------------------------------------\n");
                printf(" name : %s,mobile : %s,email : %s\n",s[i].name,s[i].mobile,s[i].email);
                printf("-------------------------------------------------------------------------------\n");
                printf("\n");
                return i;
                break;
            }
        }
    }
    if(count==0)
    {
        printf("\t\t\t---------------------------------------------\n");
        printf("%25c%45s%10c\n",'|',"\033[1;31mEntered name not found! \033[0m",'|');
        printf("\t\t\t---------------------------------------------\n");
        printf("\t\t\t---------------------------------------------\n");
        printf("%25c%40s%15c\n",'|',"\033[1;31mTry again! \033[0m",'|');
        printf("\t\t\t---------------------------------------------\n");
        /*printf("Do you want to search name again ?[1->yes/2->exit]\n");
        int value;
        scanf("%d",&value);
        if(value==1)
        {
            goto l1;
        }
        if(value==2)
        {
            return -1;
        }*/
        return -1;
    }
        
    
}

void deletecontact(contact *s,int *size)
{
    int temp = (*size);
    int res=searchcontact(s,&temp);
    int k=0,flag=0;
    for(int i=0;i<*size;i++)
    {
        if(i==res)
        {
            continue;
        }
        else
        {
            s[k]=s[i];
            k++;
            flag=1;
        }
    }
    *size=*size-1;
    if(flag)
    {
        printf("\t\t\t---------------------------------------------\n");
        printf("%25c%45s%10c\n",'|',"\033[1;32mContact deleted successfully\033[0m",'|');
        printf("\t\t\t---------------------------------------------\n");
    }
}

void createcontact(contact *s,int *size)
{
    int ret1,ret2,ret3,res1,count=0;
    char name[50];
    l3:printf("Enter the name: ");
    scanf("%[^\n]",name);
    getchar();
    ret3=validatename(name);
    if(ret3==0)
    {
        goto l3;
    }
    else
    {
        strcpy(s[*size].name,name);
    }
    char mobile[10];
    l1:printf("Enter the mobile number : ");
    scanf("%[^\n]",mobile);
    getchar();
    ret1 = validatemobile(mobile);
    res1=validatemobilealready(s,mobile);
    if(ret1==1)
    {
        goto l1;
    }
    if(res1==1)
    {
        goto l1;
    }
    strcpy(s[*size].mobile,mobile);
    l2:printf("Enter the email: ");
    char mail[50];
    scanf("%[^\n]",mail);
    getchar();
    ret2 = validateemail(s,mail,size);
    if(ret2==0)
    {
        goto l2;
    }
    else
    {
        strcpy(s[*size].email,mail);
    } 
    *size=*size+1;
    printf("\n");
    printf("\t\t\t---------------------------------------------\n");
    printf("%25c%50s%5c\n",'|',"\033[1;32mCreate contact done successfully\033[0m",'|');
    printf("\t\t\t---------------------------------------------\n");
}

void editcontact(contact *s,int size)
{
    int pos = searchcontact(s,&size);
    if(pos==-1)
        return;
    int option1;
    printf("\t\t \033[1;34mEnter the choice to edit the details\033[0m\n");
    printline();
    printf("\n");
    printf("%20c\t  %-34s%c\n",'|',"\033[1;37m1.Name\033[0m",'|');
    printf("%20c\t  %-34s%c\n",'|',"\033[1;37m2.Mobile number\033[0m",'|');
    printf("%20c\t  %-34s%c\n",'|',"\033[1;37m3.Email\033[0m",'|');
    printline();
    printf("\n");
    scanf("%d",&option1);
    getchar();
    int ret,res,ret1,res1,ret2,res2,ret3;
    char name[50],mobile[11],mail[50];
    switch(option1)
    {
        case 1:
            l1:printf("Enter the name : ");
            scanf("%[^\n]",name);
            getchar();
            ret=validatename(name);
            res=validatenamealready(s,name,&size);
            if(ret==0)
            {
                goto l1;
            }
            if(res==0)
            {
                goto l1;
            }
            strcpy(s[pos].name,name);
            break;
        case 2:
            l2:printf("Enter the mobile number : ");
            scanf("%[^\n]",mobile);
            getchar();
            ret1=validatemobile(mobile);
            res1=validatemobilealready(s,mobile);
            if(ret1==1)
            {
                goto l2;
            }
            if(res1==1)
            {
                goto l2;
            }
            strcpy(s[pos].mobile,mobile);
            break;
        case 3:
            l3:printf("Enter the email : ");
            scanf("%[^\n]",mail);
            getchar();
            ret3=validateemail(s,mail,&size);
            if(ret3==0)
            {
                goto l3;
            }
            strcpy(s[pos].email,mail);
            break;
    }
    printf("\t\t\t---------------------------------------------\n");
    printf("%25c%48s%7c\n",'|',"\033[1;32mEdit contacts done successfully\033[0m",'|');
    printf("\t\t\t---------------------------------------------\n");
}
void savecontacts(contact *s,int size)
{
    FILE *fp=fopen("data.csv","w");
    if(fp==NULL)
    {
        printf("File does not exist\n");
    }
    else
    {
        fprintf(fp,"#%d#\n",size);
        for(int i=0;i<size;i++)
        {
            fprintf(fp,"%s,%s,%s\n",s[i].name,s[i].mobile,s[i].email);
        }
    }
    fclose(fp); 
    printf("\t\t\t---------------------------------------------\n");
    printf("%25c%47s%8c\n",'|',"\033[1;32mContacts saved successfully\033[0m",'|');
    printf("\t\t\t---------------------------------------------\n");
}
int  validatemobile(char *mobile)
{
    int flag=0,count=0;
    int num = strlen(mobile);
    if(num!=10)
    {
        printf("\t\t\t\033[1;31mInvalid mobile number! X\033[0m\n");
        return 1;
    }
    else
    {
        for(int i=0;i<10;i++)
        {
            if(!isdigit(mobile[i]))
            {
                printf("\t\t\t\033[1;31mInvalid mobile number! X\033[0m\n");
                return 1;
            }
        }
    }
}
int validateemail(contact *s,char *mail,int *size)
{
    int count = 0,check=0;
    if(mail[0]=='@')
    {
        printf("\t\t\t\033[1;31mInvalid email! X\033[0m\n");
        return 0;
    }
    int length = strlen(mail);
    for(int i=0;i<length;i++)
    {
        if(mail[i]=='@')
        {
            check++;
        }
    }
    if(check==0)
    {
        printf("\t\t\t\033[1;31mInvalid email! X\033[0m\n");
        return 0;
    }
    if(strstr(mail+length-4,".com")==NULL)
    {
        printf("\t\t\t\033[1;31mInvalid email! X\033[0m\n");
        return 0;
    }
    char *p = strstr(mail,"@");
    if(*(p+1)=='.')
    {
        printf("\t\t\t\033[1;31mInvalid email! X\033[0m\n");
        return 0;
    }
    for(int i=0;i<*size;i++)
    {
        if(!strcmp(mail,s[i].email))
        {
           count=1;
        }
    }
    if(count == 1)
    {
        printf("\t\t\t\033[1;31mThe entered email already exist!! X\033[0m\n");
        return 0;
    }
    else
    {
        return 1;
    }
}
int validatename(char *name)
{
    int num,flag=0,count=0;
    num = strlen(name);  
    for(int i=0;i<num;i++)
    {
        int check = isalpha(name[i]);
        if(name[i] == ' ')
        {
            continue;
        }
        if(check==0)
        {
           flag=1;
        }
    }
    if(flag==1)
    {
        printf("\t\t\t\033[1;31mInvalid name! X\033[0m\n");
        return 0;
    }
}
int validatemobilealready(contact *str,char *mobile)
{
    int length,count=0;
    length = strlen(mobile);
    for(int i=0;i<length;i++)
    {
        if(!strcmp(mobile,str[i].mobile))
        {
            count++;
        }
    }
    if(count == 1)
    {
        printf("\t\t\t\033[1;31mThe entered number already exist!! X\033[0m\n");
        return 1;
    }
}
int validatenamealready(contact *str,char *name,int *size)
{
    int count = 0;
    for(int i=0;i<*size;i++)
    {
        if(!strcmp(name,str[i].name))
        {
            count++;
        }
    }
    if(count==1)
    {
        printf("\t\t\t\033[1;31mThe entered name already exist!! X\033[0m\n");
        return 0;
    }
}

void printline()
{
    printf("%19c",' ');
    for(int i=0;i<=30;i++)
    {
        printf("-");
    }
}