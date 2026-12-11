#include <stdio.h>
#include <stdlib.h>
#include "file.h"
#include <string.h>

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.txt", "w");

    if(fptr == NULL)
    {
        printf("Error: File could not be opened for writing.\n");
        return; 
    }

    fprintf(fptr, "%d\n", addressBook->contactCount);     

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", 
                addressBook->contacts[i].name, 
                addressBook->contacts[i].phone, 
                addressBook->contacts[i].email);
    }

    fclose(fptr);    
    printf("Contacts saved successfully to contacts.txt\n");
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr=fopen("contacts.txt","r");     

    if(fptr==NULL)
    {
        printf("file opening failed for reading\n");
        
        return;
    }

    

    fscanf(fptr,"%d\n",&addressBook->contactCount);
    

    for(int i=0;i<addressBook->contactCount;i++)
    {
       

        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fptr);   

    printf("contacts loaded successfully");


}
