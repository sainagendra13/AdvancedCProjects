#include <stdio.h>
#include "file.h"
#include "contact.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr;
    fptr=fopen("contacts.csv","w+");
    if(fptr==NULL)
    {
        perror("Failed");
        fclose(fptr);
        return;
    }
    else
    {
        fprintf(fptr,"%d\n",addressBook->contactCount);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            fprintf(fptr,"%s,%s,%s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            fprintf(fptr,"\n");
        }
    }
    fclose(fptr);
}

int validatePhoneno(const char *phone)
{
    if (strlen(phone) != 10 || phone[0]=='0') return 0; // Length should be 10 and shouldn't start with zero

    // check all digits
    for (int i = 0; phone[i] != '\0'; i++) 
    {
        if (!isdigit((unsigned char)phone[i]))
            return 0;
    }
    return 1;
}

int loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr;
    fptr=fopen("contacts.csv","r");
    if(fptr==NULL)
    {
        perror("Failed");
        return 0;
    }
    int contact_total=0;
    int find=fscanf(fptr," %d",&contact_total);
    if(find!=1)
    {
        printf("Data may be corrupted.Inital details of total number of contacts missing. Kindly check the file!!!\n");
        fclose(fptr);
        return 0;
    }
    addressBook->contactCount=contact_total;
    int flag=0;
    for(int i=0;i<addressBook->contactCount;i++)
    {
        int find=fscanf(fptr," %[^,\n],%[^,\n],%[^,\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        if(find!=3||validateName(addressBook->contacts[i].name)==0||validateEmail(addressBook->contacts[i].email)==0||validatePhoneno(addressBook->contacts[i].phone)==0)
        {
            printf("Data may be corrupted. Kindly check the file!!!\n");
            printf("Error in column ref %s or %s or %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email );
            printf("Success in name: %d\n",validateName(addressBook->contacts[i].name));
            printf("Success in email: %d\n",validateEmail(addressBook->contacts[i].email));
            printf("Success in phone no: %d\n",validatePhoneno(addressBook->contacts[i].phone));

            flag=1;
            break;
        }
    }
    if (flag==1)
    {
        fclose(fptr);
        return 0;
    }
    else if(flag==0)
    {
        fclose(fptr);
        return 1;
    }
}
    
    
