#include "contact.h"
#include <stdio.h>
#include <string.h>

// Dummy contact data
static Contact dummyContacts[] = {
    {"John Doe", "1234567890", "john@example.com"},
    {"Alice Smith", "0987654321", "alice@example.com"},
    {"Bob Johnson", "1112223333", "bob@company.com"},
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

void initialContactList(AddressBook *addressBook)
{
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
    }
}

//printline function will be invoked whenever there is need for readjustment.
void printline(int snW, int nameW, int phoneW, int emailW)
{
    printf("+");
    for (int i = 0; i < snW+2; i++) printf("-");
    printf("+");
    for (int i = 0; i < nameW+2; i++) printf("-");
    printf("+");
    for (int i = 0; i < phoneW+2; i++) printf("-");
    printf("+");
    for (int i = 0; i < emailW+2; i++) printf("-");
    printf("+\n");
}
// Auto adjusting width based on the input provided.
void computeWidth(AddressBook *addressBook, int *snwidth, int *namewidth, int *phonewidth,int *emailwidth )
{
     *snwidth = strlen("S.No")+2;
     *namewidth = strlen("Name");
     *phonewidth = strlen("Phone No");
     *emailwidth = strlen("Email");

    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int nlen = strlen(addressBook->contacts[i].name);
        int plen = strlen(addressBook->contacts[i].phone);
        int elen = strlen(addressBook->contacts[i].email);

        // max widths
        if (nlen > *namewidth) *namewidth = nlen;
        if (plen > *phonewidth) *phonewidth = plen;
        if (elen > *emailwidth) *emailwidth = elen;

    }
    printline(*snwidth, *namewidth, *phonewidth, *emailwidth);
    printf("| %-*s | %-*s | %-*s | %-*s |\n", 
           *snwidth, "S.No", *namewidth, "Name", *phonewidth, "Phone No", *emailwidth, "Email");
    printline(*snwidth, *namewidth, *phonewidth, *emailwidth);
}

void populateAddressBook(AddressBook* addressBook)
{

    int snwidth,namewidth, phonewidth,emailwidth;
    computeWidth(addressBook,&snwidth,&namewidth,&phonewidth,&emailwidth);
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("| %-*d | %-*s | %-*s | %-*s |\n",
               snwidth, i + 1,
               namewidth, addressBook->contacts[i].name,
               phonewidth, addressBook->contacts[i].phone,
               emailwidth, addressBook->contacts[i].email);
    }

    // Step 4: closing line
    printline(snwidth, namewidth, phonewidth, emailwidth);
}
void populateSelectItems(AddressBook *addressBook,int *phoneDetails,int elements)
{
    int snwidth,namewidth, phonewidth,emailwidth;
    computeWidth(addressBook,&snwidth,&namewidth,&phonewidth,&emailwidth);
    for(int j=0;j<elements;j++)
    {
            printf("| %-*d | %-*s | %-*s | %-*s |\n",
            snwidth, phoneDetails[j]+1,
            namewidth, addressBook->contacts[phoneDetails[j]].name,
            phonewidth, addressBook->contacts[phoneDetails[j]].phone,
            emailwidth, addressBook->contacts[phoneDetails[j]].email);
    }

    // Step 4: closing line
    printline(snwidth, namewidth, phonewidth, emailwidth);
    printf("\n Record found.\n");
}