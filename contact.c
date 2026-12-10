#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#include "contact.h"
#include "file.h"
#include "populate.h"

static int validPhone(char phone[])
{
    if(strlen(phone)!=10)
        return 0;

    for(int i=0;phone[i];i++)
        if(!isdigit(phone[i]))
            return 0;

    return 1;
}

static int validEmail(char email[])
{
    return strchr(email,'@') && strchr(email,'.');
}

static int validName(char name[])
{
    for(int i=0;name[i];i++)
        if(!isalpha(name[i]) && name[i]!=' ')
            return 0;

    return 1;
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount=0;
    loadContactsFromFile(addressBook);

    if(addressBook->contactCount==0)
        populateAddressBook(addressBook);
}

void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount>=MAX_CONTACTS)
    {
        printf("Address Book Full.\n");
        return;
    }

    Contact *ptr=&addressBook->contacts[addressBook->contactCount];

    printf("Enter Name : ");
    scanf(" %[^\n]",ptr->name);

    if(!validName(ptr->name))
    {
        printf("Invalid Name.\n");
        return;
    }

    printf("Enter Phone : ");
    scanf("%19s",ptr->phone);

    if(!validPhone(ptr->phone))
    {
        printf("Invalid Phone.\n");
        return;
    }

    printf("Enter Email : ");
    scanf("%49s",ptr->email);

    if(!validEmail(ptr->email))
    {
        printf("Invalid Email.\n");
        return;
    }

    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,ptr->phone)==0)
        {
            printf("Phone already exists.\n");
            return;
        }

        if(strcmp(addressBook->contacts[i].email,ptr->email)==0)
        {
            printf("Email already exists.\n");
            return;
        }
    }

    addressBook->contactCount++;
    printf("Contact created successfully.\n");
}

void searchContact(AddressBook *addressBook)
{
    int choice,found=0;
    char search[50];

    printf("\n1.Name\n2.Phone\n3.Email\nChoice: ");
    scanf("%d",&choice);

    printf("Enter Search Value: ");
    scanf(" %[^\n]",search);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;

        switch(choice)
        {
            case 1:
                match=strstr(addressBook->contacts[i].name,search)!=NULL;
                break;

            case 2:
                match=strcmp(addressBook->contacts[i].phone,search)==0;
                break;

            case 3:
                match=strcmp(addressBook->contacts[i].email,search)==0;
                break;

            default:
                printf("Invalid Choice.\n");
                return;
        }

        if(match)
        {
            found=1;

            printf("\nName : %s\n",addressBook->contacts[i].name);
            printf("Phone: %s\n",addressBook->contacts[i].phone);
            printf("Email: %s\n",addressBook->contacts[i].email);
            printf("----------------------\n");
        }
    }

    if(!found)
        printf("Contact not found.\n");
}

void editContact(AddressBook *addressBook)
{
    char phone[20];
    int index=-1,choice;

    printf("Enter Phone: ");
    scanf("%19s",phone);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)
        {
            index=i;
            break;
        }
    }

    if(index==-1)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("1.Name\n2.Phone\n3.Email\nChoice: ");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        {
            char name[50];
            printf("New Name: ");
            scanf(" %[^\n]",name);

            if(!validName(name))
            {
                printf("Invalid Name.\n");
                return;
            }

            strcpy(addressBook->contacts[index].name,name);
            break;
        }

        case 2:
        {
            char newPhone[20];

            printf("New Phone: ");
            scanf("%19s",newPhone);

            if(!validPhone(newPhone))
            {
                printf("Invalid Phone.\n");
                return;
            }

            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(i!=index &&
                   strcmp(addressBook->contacts[i].phone,newPhone)==0)
                {
                    printf("Phone already exists.\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[index].phone,newPhone);
            break;
        }

        case 3:
        {
            char email[50];

            printf("New Email: ");
            scanf("%49s",email);

            if(!validEmail(email))
            {
                printf("Invalid Email.\n");
                return;
            }

            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(i!=index &&
                   strcmp(addressBook->contacts[i].email,email)==0)
                {
                    printf("Email already exists.\n");
                    return;
                }
            }

            strcpy(addressBook->contacts[index].email,email);
            break;
        }

        default:
            printf("Invalid Choice.\n");
            return;
    }

    printf("Contact updated successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
    int choice,index=-1;
    char search[50];

    printf("1.Name\n2.Phone\n3.Email\nChoice: ");
    scanf("%d",&choice);

    printf("Enter Search Value: ");
    scanf(" %[^\n]",search);

    for(int i=0;i<addressBook->contactCount;i++)
    {
        int match=0;

        if(choice==1)
            match=strcmp(addressBook->contacts[i].name,search)==0;
        else if(choice==2)
            match=strcmp(addressBook->contacts[i].phone,search)==0;
        else if(choice==3)
            match=strcmp(addressBook->contacts[i].email,search)==0;
        else
        {
            printf("Invalid Choice.\n");
            return;
        }

        if(match)
        {
            index=i;
            break;
        }
    }

    if(index==-1)
    {
        printf("Contact not found.\n");
        return;
    }

    for(int i=index;i<addressBook->contactCount-1;i++)
        addressBook->contacts[i]=addressBook->contacts[i+1];

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}

void listContacts(AddressBook *addressBook,int sortCriteria)
{
    Contact temp;

    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=i+1;j<addressBook->contactCount;j++)
        {
            int cmp=0;

            switch(sortCriteria)
            {
                case 1:
                    cmp=strcmp(addressBook->contacts[i].name,
                               addressBook->contacts[j].name);
                    break;

                case 2:
                    cmp=strcmp(addressBook->contacts[i].phone,
                               addressBook->contacts[j].phone);
                    break;

                case 3:
                    cmp=strcmp(addressBook->contacts[i].email,
                               addressBook->contacts[j].email);
                    break;

                default:
                    printf("Invalid Choice.\n");
                    return;
            }

            if(cmp>0)
            {
                temp=addressBook->contacts[i];
                addressBook->contacts[i]=addressBook->contacts[j];
                addressBook->contacts[j]=temp;
            }
        }
    }

    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("\nName : %s\n",addressBook->contacts[i].name);
        printf("Phone: %s\n",addressBook->contacts[i].phone);
        printf("Email: %s\n",addressBook->contacts[i].email);
        printf("----------------------\n");
    }
}