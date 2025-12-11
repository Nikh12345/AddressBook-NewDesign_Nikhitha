#include <stdio.h>
#include<string.h>
#include "contact.h"
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)                  // Function to save all contacts from the address book into a file (contact.csv)
{
   FILE *my_file = fopen("contact.csv","w");                       //Open the file in write mode ("w")
    for(int i=0;i<addressBook->contactCount;i++)                   // Loop through each contact in the address book
    {
        // Write each contact as a single line, separated by commas
        // Format: Name,Phone,Email
        fprintf(my_file,"%s,%s,%s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }
    fclose(my_file);                                              //closing the file

    printf("\nContacts saved Successfully\n");                    //display that contacts saved successfully message to user
  
}


void loadContactsFromFile(AddressBook *addressBook)              // Function to load all saved contacts from the file (contact.csv)
{

    FILE *my_file = fopen("contact.csv","r");                    // Open the file in read mode ("r")
    if (my_file == NULL) 
    {
        printf("No existing contact file found. Starting fresh.\n");
        addressBook->contactCount = 0;
        return;
    }
    addressBook->contactCount = 0;                              //Initialize contact count to zero (no contacts yet)

    // Loop until fscanf stops reading 3 values
    // fscanf reads 3 fields separated by commas (Name, Phone, Email)
    while (fscanf(my_file, "%[^,],%[^,],%[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3) //Read each line from the file until the end
    {
        addressBook->contactCount++;                             //increment contact count
    }

    fclose(my_file);                                             //closing the file
    printf("Contacts loaded successfully! (%d found)\n", addressBook->contactCount);   // Display how many contacts were loaded successfully
}
    
