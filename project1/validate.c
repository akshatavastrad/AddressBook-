#include<stdio.h>
#include<string.h>
#include "contact.h"
#include<ctype.h>

// Validates the name field
int validatename(char *name)
{
    if (strlen(name) < 4) {
        printf("Name must contain at least 4 characters\n");
        return 0;
    }
    //first character must be alphabet
    if(!((name[0]>= 'a'&& name[0]<='z') || (name[0] >= 'A' && name[0]<= 'Z')))
    {
        printf("Name must start with an alphabet\n");
        return 0;
    }

    int flag = 0;
    int i=1;
    while(name[i] !='\0')
    {
        if(!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')|| name[i]==' '))
        {
            // Invalid character
            printf("Name must contain alphabet and space");
            flag = 1;
            break;
        }
        i++;
    }
    if(flag == 0)
  {
    printf("Input is correct\n");
    return 1;
  }
  return 0;
}


// Validates the phone number field
int validatephone(char *phone,AddressBook *addressBook)
{

    if(phone[0] < '6' || phone[0] > '9')
    {
        printf("First digit must be between 6 and 9!\n");
        return 0;
    }
    
     if(strlen(phone) != 10)          
    {
        printf("Phone number must be exactly 10 digits\n");
        return 0;
    }

    for(int i=1;phone[i] != '\0';i++)
    {
        if(phone[i] < '0' || phone[i] > '9')          
        {
            printf("Symbols/Alphabets are not allowed in phone number\n");
            return 0;
        }
    }

    for(int i=0;i<(addressBook->contactCount);i++)
    {
           if(strcmp(addressBook->contacts[i].phone,phone) == 0)   
           {
            printf("Phone number already exists in addressbook\n");
            return 0;
           }

    }

    return 1;
}

// Validates the email address field
int validateemail(char *email, AddressBook *addressBook)
{
    int check = 0;
    for (int i = 0; i < (addressBook->contactCount); i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)  
        {
            check = 1;
            break;
        }
    }
    if (check == 1)
    {
        printf("Email already exists.\n");
        return 0;
    }

    char *index1 = strchr(email, '@');   
    if (index1 == NULL) {
        printf("Missing @ symbol\n");
        return 0;
    }

    char *index2 = strchr(email, '.');  
    if (index2 == NULL) {
        printf("Domain missing (.)\n");
        return 0;
    }

    if (index2 < index1) {
        printf("The . (dot) must appear after @, not before\n");
        return 0;
    }

    int Count = 0;
    for (int i = 0; email[i]; i++)
    {
        if (email[i] == '@')  
        {
            Count++;
        }
    }

    if (Count != 1) {
        printf("Multiple or double @ symbols are not allowed\n");
        return 0;               
    }

    for (int i = 0; email[i]; i++)
    {
        if ((email[i] >= 'a' && email[i] <= 'z') || (email[i] == '@') || (email[i] == '.') || (email[i]>=48 && email[i]<=57))
        {
          return 1;
        }
        else
        {
            printf("Invalid symbol used. Only @ and . are allowed.\n");
            return 0;
        }
    }

    //No extra characters after final domain
    char *ext = strrchr(email, '.') + 1;
    for (int i = 0; ext[i] != '\0'; i++) {
        if (!isalpha(ext[i])) {
            printf("After the final domain, no extra characters are allowed\n");
            return 0;
        }
    }

    if ( isalnum(*(index1 - 1)) && isalpha(*(index1 + 1)) )    
    {                                                               
        if ( isalpha(*(index2 - 1)) && isalpha(*(index2 + 1)) )
        {
            return 1;
        }
        else {
            printf("Invalid domain format\n");
            return 0;
        }
    }
    else {
        printf("Characters missing before or after @\n");
        return 0;
    }
}

