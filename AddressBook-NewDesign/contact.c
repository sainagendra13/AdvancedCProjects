#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
#include <stdio_ext.h>

void toLowerCopy(const char *src, char *dest) {
    int i;
    for (i = 0; src[i]; i++) {
        dest[i] = tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

int validateName(const char *name) {
    if (strlen(name) == 0) return 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' '&&name[0]!=' ')
            return 0;
    }
    return 1;
}


int validatePhone(const char *phone, AddressBook *addressBook) {
    if (strlen(phone) != 10 || phone[0]=='0') return 0; // Length should be 10 and shouldn't start with zero

    // check all digits
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit((unsigned char)phone[i]))
            return 0;
    }

    // check uniqueness
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
            return 2; // Return 2 means duplicate is present.
        }
    }
    return 1;
}

int validateEmail(const char *email)
{
    char *atrate=strchr(email,'@'); //atleast one @ should be present
    if(!atrate) return 0;

    char *space=strchr(email,' '); //spaces shouldn't be present in email address
    if(space) return 0;

    char *end=strstr(email,".com"); //end should have .com
    if(!end || *(end+4)!='\0') return 0;

    if(!isalnum(email[0])|| end==atrate+1) return 2; //atleast one alpha numeric before @
    return 1;
}

int caseInsensitiveCmp(const char *s1, const char *s2) 
{
    while (*s1 && *s2) 
    {
        char c1 = tolower((unsigned char)*s1);
        char c2 = tolower((unsigned char)*s2);

        if (c1 != c2)
            return c1 - c2; // return difference if not equal

        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}


int compareNameAsc(const void *a, const void *b)
{
    Contact *c1 = (Contact *)a;
    Contact *c2 = (Contact *)b;
    return caseInsensitiveCmp(c1->name, c2->name);
}

int compareNameDesc(const void *a, const void *b) 
{
    return compareNameAsc(b, a);
}

int comparePhoneAsc(const void *a, const void *b) 
{
    Contact *c1 = (Contact *)a;
    Contact *c2 = (Contact *)b;
    return strcmp(c1->phone, c2->phone);
}

int comparePhoneDesc(const void *a, const void *b) 
{
    return comparePhoneAsc(b, a);
}

int compareEmailAsc(const void *a, const void *b)
{
    Contact *c1 = (Contact *)a;
    Contact *c2 = (Contact *)b;
    return strcmp(c1->email, c2->email);
}

int compareEmailDesc(const void *a, const void *b) 
{
    return compareEmailAsc(b, a);
}

int  searchByName(AddressBook *addressBook,const char *name)
{
    int count=0;
    char copy1[50], copy2[50];
    toLowerCopy(name, copy1);
    int phoneindex[addressBook->contactCount];
    for(int i=0,k=0;i<addressBook->contactCount;i++)
    {
        toLowerCopy(addressBook->contacts[i].name, copy2);
        if (strcmp(copy2,copy1)==0)
        {
            phoneindex[k++]=i;
            count++;
        }
    }
    if(count>0) populateSelectItems(addressBook,phoneindex,count);
    else 
    {
        printf("No records were found!!! Please enter try again.\n");
    }
    return count;
}

int searchByPhone(AddressBook *addressBook,const char *phone)
{
    int flag=0;
    int phoneindex[1];
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            flag=1;
            phoneindex[0]=i;
            break;
        }
    }
    if(flag) populateSelectItems(addressBook,phoneindex,1);
    else 
    {
        printf("No records were found!!! Please enter try again.\n");
    }
    return flag;
}

int searchByEmail(AddressBook *addressBook,const char *email)
{
    int phoneindex[addressBook->contactCount];
    int count=0;
    for(int i=0,k=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
        {
            phoneindex[k++]=i;
            count++;
        }  
    }
    if(count>0) populateSelectItems(addressBook,phoneindex,count);
    else 
    {
        printf("No records were found!!! Please enter try again.\n");
    }
    return count;
}

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    AddressBook addressBook2=*addressBook;

    int sortcriteria=0;
    do
    {   
        printf("\nSorting Criteria\n");
        printf("1: Existing Order\n");
        printf("2: By Name in Ascending Order\n");
        printf("3: By Name in Descending Order\n");
        printf("4: By Phone number in Ascending order\n");
        printf("5: By Phone number in Descending order\n");
        printf("6: By Email in Ascending order\n");
        printf("7: By Email in Descending order\n");
        printf("8: Exit\n");
        printf("\nEnter the sort criteria: ");
        if(scanf("%d", &sortcriteria)!=1)
        {
            printf("Please enter valid input\n");
            __fpurge(stdin);
            sortcriteria=-1;
            continue;
        }
        switch (sortcriteria)
        {
        case 1:
            populateAddressBook(addressBook);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch;
            scanf(" %c",&ch);
            if(ch=='Y'||ch=='y') saveContactsToFile(addressBook);
            else if (ch=='N'||ch=='n') break;
            break;
        case 2:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), compareNameAsc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch1;
            scanf(" %c",&ch1);
            if(ch1=='Y'||ch1=='y') saveContactsToFile(&addressBook2);
            else if (ch1=='N'||ch1=='n') break;
            break;
        case 3:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), compareNameDesc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch2;
            scanf(" %c",&ch2);
            if(ch2=='Y'||ch2=='y') saveContactsToFile(&addressBook2);
            else if (ch2=='N'||ch2=='n') break;
            break;
        case 4:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), comparePhoneAsc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch3;
            scanf(" %c",&ch3);
            if(ch3=='Y'||ch3=='y') saveContactsToFile(&addressBook2);
            else if (ch3=='N'||ch3=='n') break;
            break;
        case 5:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), comparePhoneDesc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch4;
            scanf(" %c",&ch4);
            if(ch4=='Y'||ch4=='y') saveContactsToFile(&addressBook2);
            else if (ch4=='N'||ch4=='n') break;
            break;
        case 6:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), compareEmailAsc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch5;
            scanf(" %c",&ch5);
            if(ch5=='Y'||ch5=='y') saveContactsToFile(&addressBook2);
            else if (ch5=='N'||ch5=='n') break;
            break;
        case 7:
            qsort(addressBook2.contacts, addressBook2.contactCount, sizeof(Contact), compareEmailDesc);
            populateAddressBook(&addressBook2);
            printf("\nPlease press Y if you want save details to file in current format. Press N if not required\n");
            char ch6;
            scanf(" %c",&ch6);
            if(ch6=='Y'||ch6=='y') saveContactsToFile(&addressBook2);
            else if (ch6=='N'||ch6=='n') break;
            break;
        case 8:
            break;
        default:
            printf("Please try again!!\n");
        }


    } while (sortcriteria!=8);
    
}

int initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
   // initialContactList(addressBook);
  //  populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    int check_load=loadContactsFromFile(addressBook);
    if(check_load==0) return 0;
    else return 1;
}

void saveAndExit(AddressBook *addressBook) 
{
    listContacts(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    Contact newcontact;
    int valid=0;
    do
    {
        printf("Enter the Name: ");
        scanf(" %49[^\n]",newcontact.name);
        valid=validateName(newcontact.name);
        if(!valid) printf("Invalid name! Please enter proper name with only alphabets and spaces.\n");
    } while (!valid);
    
    do
    {
        printf("Enter the Phone no: ");
        scanf("%s",newcontact.phone);
        getchar();
        valid=validatePhone(newcontact.phone,addressBook);
        if(valid==0) printf("Please enter proper 10 digit phone number and zero should not be starting value!!!\n");
        else if(valid==2) printf("Phone no already present in Address Book for existing contact. Kindly enter different phone number\n");
    } while (valid!=1);
    
    do
    {
        printf("Enter the Email Id: ");
        scanf("%s",newcontact.email);
        getchar();
        valid=validateEmail(newcontact.email);
        if(valid==0) printf("Please enter emaild id which should include @ and end with .com. Also no spaces allowed.\n");
        if (valid==2) printf("Email Id should have alpha numeric characters before @ and domain name should before @ and .com\n");
    } while (valid!=1);

    if(addressBook->contactCount<MAX_CONTACTS)
    {
        addressBook->contacts[addressBook->contactCount++]=newcontact;
        printf("Contact has been added successfully\n");
    }
    else
    {
        printf("Address Book is full. Either there is need to exisiting contact or create a new address book.\n");
    }
    
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int option=0;
    int flag=0;
    do
    {
        printf("\nSearch Contact details\n");
        printf("1: Search by Name:\n");
        printf("2: Search by Phone number:\n");
        printf("3: Search by Email ID:\n");
        printf("4: Exit\n");
        printf("Select the option: ");
        if(scanf("%d", &option)!=1)
        {
            printf("Please enter valid input\n");
            __fpurge(stdin);
            option=-1;
            continue;
        }
        switch (option)
        {
        case 1:
            do
            {
                printf("Please enter the Name: ");
                char name[50];
                scanf(" %49[^\n]",name);
                if(strlen(name)>0) searchByName(addressBook,name);
                else
                {
                    printf("Invalid input!!!Please try again.\n");
                    flag=1;
                }
            }while(flag);
            break;
            
        case 2:
            do
            {
                printf("Please enter the Phone number: ");
                char phone[20];
                scanf("%s",phone);
                getchar();
                if(strlen(phone)>0) searchByPhone(addressBook,phone);
                else
                {
                    printf("Invalid input!!!Please try again.\n");
                    flag=1;
                }
            }while(flag);
            break;
        case 3:
            do
            {
                printf("Please enter the Email: ");
                char email[50];
                scanf(" %49[^\n]",email);
                if(strlen(email)>0) searchByEmail(addressBook,email);
                else
                {
                    printf("Invalid input!!!Please try again.\n");
                    flag=1;
                }
            }while(flag);
            break;
        case 4:
            break;
        default:
            printf("Invalid option selected.Please try again!!!\n");
        }
    
    } while (option!=4);
    
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
        int index=0;
        int valid=0;
        populateAddressBook(addressBook);
        printf("\nPlease enter the index that you wish to modify: ");
        scanf("%d",&index);
        if(index<0 ||index>addressBook->contactCount) 
        {
            printf("Incorrect input!Please try again.\n");
            return;
        }
        else
        {
            int phonedetails[1]={index-1};
            Contact newcontact;
            printf("Enter the details to update or press Enter to skip the update\n");
            getchar();
            do
            {
                printf("Enter the Name: ");
                fgets(newcontact.name, sizeof(newcontact.name), stdin);
                newcontact.name[strcspn(newcontact.name, "\n")] = '\0';
                if (strlen(newcontact.name) == 0) break;
                else
                {
                    valid=validateName(newcontact.name);
                    if(valid) strcpy(addressBook->contacts[index-1].name,newcontact.name);
                    else if(!valid) printf("Invalid name! Please enter proper name with only alphabets and spaces.\n");
                }
            } while (!valid);
    
            do
            {
                printf("Enter the Phone no: ");
                fgets(newcontact.phone, sizeof(newcontact.phone), stdin);
                newcontact.phone[strcspn(newcontact.phone, "\n")] = '\0';
                if (strlen(newcontact.phone) == 0) break;
                else
                {
                    valid=validatePhone(newcontact.phone,addressBook);
                    if(valid==1) strcpy(addressBook->contacts[index-1].phone,newcontact.phone);
                    else if(valid==0) printf("Please enter proper 10 digit phone number!!!\n");
                    else if(valid==2) printf("Phone no already present in Address Book for existing contact. Kindly enter different phone number\n");
                }
        
            } while (valid!=1);
    
            do
            {
                printf("Enter the Email Id: ");
                fgets(newcontact.email, sizeof(newcontact.email), stdin);
                newcontact.email[strcspn(newcontact.email, "\n")] = '\0';
                if (strlen(newcontact.email) == 0) break;  // skip
                else
                {
                    valid=validateEmail(newcontact.email);
                    if(valid==1) strcpy(addressBook->contacts[index-1].email,newcontact.email);
                    else if(valid==0) printf("Please enter emaild id which should include @ and end with .com. Also no spaces allowed.\n");
                    else if (valid==2) printf("Email Id should have alpha numeric characters before @ and domain name should before @ and .com\n");
                }
            } while (valid!=1);
            printf("\nRecord has been updated successfully!\n");
            populateSelectItems(addressBook,phonedetails,1);
        }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int option;
    do
    {
        printf("\nDelete Contact Menu\n");
        printf("1. Delete by Name\n");
        printf("2. Delete by Phone\n");
        printf("3. Delete by Email\n");
        printf("4. Exit\n");
        printf("Enter option: ");
        if((scanf("%d", &option))!=1)
        {
            printf("Invalid input. Please enter again");
            __fpurge(stdin);
            continue;
        }
        switch (option)
        {
            case 1:
                printf("Please enter the name: ");
                char name[50];
                scanf(" %49[^\n]",name);
                if(searchByName(addressBook,name)>0)
                {
                    printf("Please provide the index of the record to delete which is displayed: ");
                    int confirm;
                    scanf(" %d",&confirm);
                    for (int i = confirm-1; i < addressBook->contactCount - 1; i++) 
                    {
                        addressBook->contacts[i] = addressBook->contacts[i + 1];
                    }
                    addressBook->contactCount--;
                    printf("Record has been successfully deleted.\n");
                }
                else break;
                break;
            
            case 2:
                printf("Enter Phone number: ");
                char phone[20];
                scanf("%s",phone);
                getchar();
                if(searchByPhone(addressBook,phone)==1)
                {
                    printf("Please provide the index of the record to delete which is displayed: ");
                    int confirmP;
                    scanf(" %d",&confirmP);
                    for (int i = confirmP-1; i < addressBook->contactCount - 1; i++) 
                    {
                        addressBook->contacts[i] = addressBook->contacts[i + 1];
                    }
                    addressBook->contactCount--;
                    printf("Record has been successfully deleted.\n");
                }
                else break;
                break;
            case 3:
                printf("Please enter the email: ");
                char email[50];
                scanf(" %49[^\n]",email);
                if(searchByEmail(addressBook,email)>0)
                {
                    printf("Please provide the index of the record to delete which is displayed: ");
                    int confirmE;
                    scanf(" %d",&confirmE);
                    for (int i = confirmE-1; i < addressBook->contactCount - 1; i++) 
                    {
                        addressBook->contacts[i] = addressBook->contacts[i + 1];
                    }
                    addressBook->contactCount--;
                    printf("Record has been successfully deleted.\n");
                }
                else break;
                break;

            default:
                break;
        }
    }while(option!=4);
}

