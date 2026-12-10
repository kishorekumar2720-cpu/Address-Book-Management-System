#include<stdio.h>
#include "contact.h"
#include "file.h"

int main()
{
    int choice,sortChoice;
    AddressBook addressBook;

    initialize(&addressBook);

    do
    {
        printf("\nAddress Book Menu\n");
        printf("1.Create Contact\n");
        printf("2.Search Contact\n");
        printf("3.Edit Contact\n");
        printf("4.Delete Contact\n");
        printf("5.List Contacts\n");
        printf("6.Save Contacts\n");
        printf("7.Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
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
                printf("1.Name\n2.Phone\n3.Email\nChoice: ");
                scanf("%d",&sortChoice);
                listContacts(&addressBook,sortChoice);
                break;

            case 6:
                saveContactsToFile(&addressBook);
                break;

            case 7:
                saveContactsToFile(&addressBook);
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    }while(choice!=7);

    return 0;
}