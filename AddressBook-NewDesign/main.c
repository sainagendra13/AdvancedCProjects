#include <stdio.h>
#include <stdlib.h>
#include "contact.h"
#include "file.h"
#include <stdio_ext.h>

int main() {
    int choice;
    AddressBook addressBook;
    int check=initialize(&addressBook); // Initialize the address book
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    printf("\t\t\tADDRESS BOOK\t\t\t");
    printf("\n----------------------------------------------------------------------------------------------------------\n");
    if(check==0)
    {
        printf("CSV file corrupted. Please check it\n");
        return 1;
    }
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts and Exit\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice)!=1)
        {
            printf("Please enter valid input\n");
            __fpurge(stdin);
            choice=-1;
            continue;
        }
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            case 7:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
    return 0;
}