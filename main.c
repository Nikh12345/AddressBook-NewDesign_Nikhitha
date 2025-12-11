/*
    The Address Book project is a C program that uses structures, pointers, and file handling to manage contact details like name, phone, and email.
    It allows users to create, search, edit, delete, and list contacts easily.
    Contacts are stored using pointers for efficient memory handling and can be saved to or loaded from a file.
    It acts as a simple contact management system using core C concepts.
*/
#include <stdio.h>                                                      //header file
#include "contact.h"                                                    //User defined header file contact.h

int main() {
    int choice, sortChoice;                                             //choice is declared
    AddressBook addressBook;                                            //addressBook structure variable to store contacts and contact count
    initialize(&addressBook);                                           // Initialize the address book
                                                              
    do {                                                                //using do while loop we can print the menu atleast once before checking conditon
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {                                               //Using switch case we can select the option skipping other options
            case 1:
                createContact(&addressBook);                            //create function call
                break;
            case 2:
                if((searchContact(&addressBook)) == -1)                 //search function call             
                {
                    printf("\nContact Not Found\n");
                }
                else
                {
                    printf("\nContact Found \n");
                }
                break;
            case 3:
                editContact(&addressBook);                            //edit function call
                break;
            case 4:
                deleteContact(&addressBook);                           //delete function call
                break;
            case 5:          
                listContacts(&addressBook, sortChoice);                 //list or display function call
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);                       //saving the contacts using savecontats function call
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}
