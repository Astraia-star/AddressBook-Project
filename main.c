#include <stdio.h>       // In main.c we created structure variable and function call is present here not definiton.
#include "contact.h"     // Our header file(i.e the header file we created)

int main() {
    int choice;
    AddressBook addressBook;     // Structure variable (just like struct student S1[S1 is the variable name]) // AddressBook = Datatype or Structure & addressBook= variable name // Memeory will be allocated now for the structure when we call the variable name
    initialize(&addressBook); // Initialize the address book //Here it is pass bye reference methos(passing address) //Changes  will be automatically updated.

    do {                                    // It will anyways print the option and we can select which operation to do,then switch will do the rest based on our selected option
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {             // All the function call are present here below
            case 1:                     // This will call the createcontact function........each case will call some functions like that
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);         // This will call searchContact  funtion1s
                break;
            case 3:
                editContact(&addressBook);          // This will call editContact function
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("Saving and Exiting...\n");          // This will save and exit the program.
                saveContactsToFile(&addressBook);           // NEVER COMMENT THIS  
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
