#include <stdio.h>
#include "contact.h"
#include "file.h"
#define CYAN "\033[36m"
#define RESET "\033[0m"

int main() 
{
    int choice;
    
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    
  

    do 
    {
        printf("-----------Address Book Menu:---------\n");
        printf(CYAN"1. Create contact\n"RESET);
        printf(CYAN"2. Search contact\n"RESET);
        printf(CYAN"3. Edit contact\n"RESET);
        printf(CYAN"4. Delete contact\n"RESET);
        printf(CYAN"5. List all contacts\n"RESET);
    	printf(CYAN"6. Save and Exit\n"RESET);		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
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
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
