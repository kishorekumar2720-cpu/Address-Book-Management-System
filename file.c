#include <stdio.h>
#include "file.h"

#define DEFAULT_FILE "telephone.csv"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen(DEFAULT_FILE,"w");

    if(fp==NULL)
    {
        printf("Unable to save file.\n");
        return;
    }

    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp=fopen(DEFAULT_FILE,"r");

    if(fp==NULL)
        return;

    addressBook->contactCount=0;

    while(addressBook->contactCount<MAX_CONTACTS &&
          fscanf(fp,"%49[^,],%19[^,],%49[^\n]\n",
          addressBook->contacts[addressBook->contactCount].name,
          addressBook->contacts[addressBook->contactCount].phone,
          addressBook->contacts[addressBook->contactCount].email)==3)
    {
        addressBook->contactCount++;
    }

    fclose(fp);
}