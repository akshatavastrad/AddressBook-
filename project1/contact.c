#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

int foundMatches[100]; 
int matchCount = 0;

// Lists all contacts and allows sorting by different fields
void listContacts(AddressBook *addressBook) 
{
    printf("1.sort by name\n2.sort by phone\n3.sort by email\n0.Exit\n");

    printf("Enter your choice:\n");

    int choice = 0;
    if (scanf("%d", &choice) != 1) {
            
            while (getchar() != '\n'); 
            
            printf("Invalid input..\n");
            return; 
        }
    
    switch(choice)
    {
        case 0:
            return; // Exit menu option
        case 1:

        for(int i=0;i<(addressBook->contactCount-1);i++)
        {
            for(int j=0;j<(addressBook->contactCount-i-1);j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)   //if first contact name comes after second,swap them
                {
                    Contact temp=addressBook->contacts[j];  
                    addressBook->contacts[j]=addressBook->contacts[j+1];                  
                    addressBook->contacts[j+1]=temp;
                }
                
            }
        }
        break;

        case 2:
        for(int i=0;i<(addressBook->contactCount-1);i++)
        {
            for(int j=0;j<(addressBook->contactCount-i-1);j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0) // If the first number is greater than the second,swap them
                {
                      Contact temp=addressBook->contacts[j];
                      addressBook->contacts[j]=addressBook->contacts[j+1];
                      addressBook->contacts[j+1]=temp;
                }
                
            }
        }
        break;

        case 3:
        for(int i=0;i<(addressBook->contactCount-1);i++)
        {
            for(int j=0;j<(addressBook->contactCount-i-1);j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)  // If first string comes after second alphabetically,swap them
                {
                      Contact temp=addressBook->contacts[j];
                      addressBook->contacts[j]=addressBook->contacts[j+1];
                      addressBook->contacts[j+1]=temp;
                }
                
            }
        }
        break;

        default:
        printf("Invalid choice\n");
        return;
        
    }
    printf("\n%s%23s%15s%30s\n","Index","Name","Phone","Email"); 
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%d%28s%15s%30s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    
}

// Initializes the address book by loading from file
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

// Saves contacts to file and exits the program
void saveAndExit(AddressBook *addressBook)
 {
    saveContactsToFile(addressBook); 
    exit(EXIT_SUCCESS); 
}

// Prompts user for details to create a new contact
void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    printf("Enter the details to create a contact:\n");

    printf("Enter the Name:\n");
    char str_name[50];
    int valid_name = 0;
    
    for (int i = 0; i < 3; i++) {
        scanf(" %[^\n]", str_name); 
        
        if (validatename(str_name)) {
            strcpy(addressBook->contacts[addressBook->contactCount].name, str_name); 
            valid_name = 1;
            break;
        }
        printf("Invalid name. Attempt %d of 3 failed. Try again:\n", i + 1);
    }
    if (valid_name == 0) {
        printf("Maximum attempts reached. Returning to menu.\n");
        return;
    }

    printf("Enter the phone number:\n");
    char str_phone[20];
    int valid_phone = 0;
    
    for (int i = 0; i < 3; i++) {
        scanf("%s", str_phone);
        
        if (validatephone(str_phone, addressBook)) {
            strcpy(addressBook->contacts[addressBook->contactCount].phone, str_phone); 
            valid_phone = 1;
            break;
        }
        printf("Invalid phone. Attempt %d of 3 failed. Try again:\n", i + 1);
    }
    if (valid_phone == 0) {
        printf("Maximum attempts reached. Returning to menu.\n");
        return;
    }

    printf("Enter the email:\n");
    char str_email[50]; 
    int valid_email = 0;
    
    for (int i = 0; i < 3; i++) {
        scanf("%s", str_email);
        
        if (validateemail(str_email, addressBook)) {
            strcpy(addressBook->contacts[addressBook->contactCount].email, str_email);   
            valid_email = 1;
            break;
        }
        printf("Invalid email. Attempt %d of 3 failed. Try again:\n", i + 1);
    }
    if (valid_email == 0) {
        printf("Maximum attempts reached. Returning to menu.\n");
        return;
    }

    addressBook->contactCount++;     
    printf("Contact created successfully!\n");
}

// Searches for a contact by name, phone, or email
int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    printf("1.Search by name\n2.Search by phone\n3.Search by email\n0.Exit\n");
    printf("Enter your choice\n");
     
    int choice = 0;
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n'); 
        printf("Invalid input..\n");
        return 0; 
    }
    
    matchCount = 0; 

    switch(choice)
    {
        case 0: // Exit option
            return 0;
        case 1: {
            printf("Enter the name:\n");
            char name[50];
            scanf(" %[^\n]", name);
            
            for(int i = 0; i < addressBook->contactCount; i++) {
                if(strcasecmp(addressBook->contacts[i].name, name) == 0) {
                    foundMatches[matchCount++] = i;
                }
            }
            break;
        }
        case 2: {
            printf("Enter the phone number:\n");
            char phone[20];
            scanf("%s", phone);
            
            for(int i = 0; i < addressBook->contactCount; i++) {
                if(strcmp(addressBook->contacts[i].phone, phone) == 0) {
                    foundMatches[matchCount++] = i;
                }
            }
            break;
        }
        case 3: {
            printf("Enter the email:\n");
            char email[50];
            scanf("%s", email);
            
            for (int i = 0; i < addressBook->contactCount; i++) {
                if(strcmp(addressBook->contacts[i].email, email) == 0)  //compare emails 
                { 
                    foundMatches[matchCount++] = i;
                }
            }
            break;
        }
        default:
            printf("Invalid choice\n");
            return 0;
    }

    if (matchCount == 0) {
        printf("Contact not found.\n");
        return 0;   
    }

    printf("\nFound %d matching contact(s):\n", matchCount);
    printf("\n%s%23s%15s%30s\n", "S.No", "Name", "Phone", "Email"); 
    
    for (int i = 0; i < matchCount; i++) {
        int idx = foundMatches[i];
        printf("%d%28s%15s%30s\n", 
               i + 1, 
               addressBook->contacts[idx].name, 
               addressBook->contacts[idx].phone, 
               addressBook->contacts[idx].email);
    }

    return 1; 
}

// Edits an existing contact's fields
void editContact(AddressBook *addressBook)
{   
    if (searchContact(addressBook) == 0) {
        return; 
    }
    
    int selectedSerial = 1;

    if (matchCount > 1) {
        printf("\nEnter the S.No of the contact you want to edit (1 to %d, or 0 to Exit): ", matchCount);
        if (scanf("%d", &selectedSerial) != 1 || selectedSerial < 0 || selectedSerial > matchCount) {
            while (getchar() != '\n'); 
            printf("Invalid selection.\n");
            return;
        }
        if (selectedSerial == 0) return; // Exit option
    }

    int index = foundMatches[selectedSerial - 1];

    printf("\nEnter what you want to edit:\n 1.Name\n 2.Phone\n 3.email\n 0.Exit\n");
    printf("Enter your choice\n");

    int choice = 0;
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n'); 
        printf("Invalid input..\n");
        return; 
    }
    
    int valid = 0; 

    switch(choice)
    {
        case 0:
            return; // Exit menu option
        case 1:
            printf("Enter the new name:\n");
            char temp1[50]; 
            
            for (int i = 0; i < 3; i++) {
                scanf(" %[^\n]", temp1);
                if (validatename(temp1)) {
                    strcpy(addressBook->contacts[index].name, temp1); 
                    printf("Name updated successfully!\n");
                    valid = 1;
                    break;
                }
                printf("Invalid name. Attempt %d of 3 failed. Try again:\n", i + 1);
            }
            break;

        case 2: 
            printf("Enter the new phone number:\n");
            char temp2[50];
            
            for (int i = 0; i < 3; i++) {
                scanf("%s", temp2);
                if (validatephone(temp2, addressBook)) {
                    strcpy(addressBook->contacts[index].phone, temp2);    
                    printf("Phone number updated successfully!\n");
                    valid = 1;
                    break;
                }
                printf("Invalid phone. Attempt %d of 3 failed. Try again:\n", i + 1);
            }
            break;

        case 3:
            printf("Enter the new email:\n");
            char temp3[50];
            
            for (int i = 0; i < 3; i++) {
                scanf("%s", temp3);
                if (validateemail(temp3, addressBook)) {
                    strcpy(addressBook->contacts[index].email, temp3);  
                    printf("Email updated successfully!\n");
                    valid = 1;
                    break;
                }
                printf("Invalid email. Attempt %d of 3 failed. Try again:\n", i + 1);
            }
            break;

        default:
            printf("Invalid choice\n");
            return;
    }

    if (valid == 0) {
        printf("Maximum attempts reached. Edit failed.\n");
    }
}

// Deletes a contact from the address book
void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
    if(searchContact(addressBook) == 0)
    {
        //return;        
    }

    int selectedSerial = 1;

    if (matchCount > 1) {
        printf("\nEnter the S.No of the contact you want to delete (1 to %d, or 0 to Exit): ", matchCount);
        if (scanf("%d", &selectedSerial) != 1|| selectedSerial < 0|| selectedSerial> matchCount) {
            while (getchar() != '\n'); 
            printf("Invalid selection.\n");
            return;
        }
        if (selectedSerial == 0) return; // Exit option
    }

    int index = foundMatches[selectedSerial - 1];
    
    printf("Deleting contact: %s,%s,%s\n",
            addressBook->contacts[index].name,
            addressBook->contacts[index].phone,
            addressBook->contacts[index].email);

    // Confirmation before delete
    printf("Are you sure you want to delete? (Y/N): ");
    char confirm;
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y') {
        for(int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i+1]; 
        }
        
        addressBook->contactCount--; 
        printf("Contact Deleted successfully\n");
    } else {
        printf("Deletion cancelled.\n");
    }
}