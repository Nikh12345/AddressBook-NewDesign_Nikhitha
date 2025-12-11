#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include<ctype.h>
#include "file.h"
#include "populate.h"

int found_contact_index[50];


//function definitions 

//name validation
int valid_name(char name[])
{
    for(int i=0;name[i]!='\0';i++)
    {
        if(!((isalpha(name[i])) || name[i]==' '))               //name should contains only alphabets and spaces
        {
            return 1;
        }
    }
    return 0;
}

//phone number validation
int valid_phone(char phone[])
{
    int length = strlen(phone);
    if (length != 10)                                           //phone number should be exactly 10 digit 
    { 
        return 1;  
    }
    for(int i=0;phone[i]!='\0';i++)
    {
        if(!(isdigit(phone[i])))
        {
            return 1;
        }
    }
    return 0;
}
//email id validation
int valid_email(char email[])
{
    int atcount = 0;
    int length = strlen(email);//length of the email
    //email should not start or end with @ or . 
    if(email[0]=='@' || email[0]=='.' || email[length-1]=='@' || email[length-1]=='.')
    {
        return 1;
    }
    //the email should not start with numbers 
    if(isdigit(email[0]))
    {
        return 1;
    }
    //1 @ should be present
    if(strchr(email,'@')==NULL)
    {
        return 1;
    }

    for(int i=0;email[i]!='\0';i++)
    {
        //email id should not contain uppercase characters and space
        if(isupper(email[i]) || email[i]==' ')
        {
            return 1;
        }
    }
    //email should end with .com
    if(!(email[length-1]=='m' && email[length-2]=='o' && email[length-3]=='c' && email[length-4]=='.'))
    {
        return 1;
    }
    //atleast 1 character between @ and .com
    for(int i=0;email[i]!='\0';i++)
    {
        if(email[i]=='@')
        {
            atcount=i;
        }
        if((length-atcount)<=5)
        {
            return 1;
        }
    }
    return 0;

}
//check for duplicates
int duplicate(AddressBook *addressBook, char name[], char phone[], char email[])
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,name)==0 || strcmp(addressBook->contacts[i].phone,phone)==0 ||strcmp(addressBook->contacts[i].email,email)==0)
        {
            return 1;
        }
    }
    return 0;
}

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    /* Define your logic here*/
    int list_option;
    printf("\nEnter sorting option in which way you want to sort the list of contacts in the AddressBook \n");
    printf("List of contacts:\n1.By name\n2.By Phone Number\n3.By Email-ID\n");
    printf("Select option : ");
    scanf("%d",&list_option);

    switch(list_option)
    {
        case 1:
        printf("\nSorting the list of contacts by Name :\n");
        printf("\n");
        printf("Sl.No\t\tName\t\tPhone\t\t\tEmail ID\n");
        printf("------------------------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0)     //compare two strings if str1 less than str2 no sorting condition false
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
        //printing contacts 
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf("%d\t\t%s\t\t%s\t\t%s\n",
                    i+1,
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
        }
        break;

        case 2:
        printf("\nSorting the list of contacts by Phone Number :\n");
        printf("\n");
        printf("Sl.No\t\tName\t\tPhone\t\t\tEmail ID\n");
        printf("------------------------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=i+1;j<addressBook->contactCount;j++)
            {
                if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone)>0)  //compare two strings if str1 less than str2 no sorting condition false
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
        //printing contacts 
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf("%d\t\t%s\t\t%s\t\t%s\n",
                    i+1,
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
        }
        break;
        case 3:
        printf("\nSorting the list of contacts by Email ID :\n");
        printf("\n");
        printf("Sl.No\t\tName\t\tPhone\t\t\tEmail ID\n");
        printf("------------------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for (int j = i + 1; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[i].email, addressBook->contacts[j].email) > 0)        //compare two strings if str1 less than str2 no sorting condition false
                {
                    Contact temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
        }
        //printing contacts
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf("%d\t\t%s\t\t%s\t\t%s\n",
                    i+1,
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
        }
        break;
        default:
        printf("Invalid input\n");
        break;
    }  
}
    
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;                                                //initializing contact count with zero before creating contact 
    //populateAddressBook(addressBook);                                           //to store duplicate contacts 
    
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);                                              // Save contacts to file
    exit(EXIT_SUCCESS);                                                           // Exit the program
}

void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    if (addressBook->contactCount >= MAX_CONTACTS)                                //checking that contact count should be less than maximum contacts(100)
    {
        printf("\nAddress Book is full.\n");                                      //printing addressbook full that user can understand
        return;                                                                   //Exit function
    }
    Contact newcontact;                                                           //structure name is contact and structure variable is newcontact temporary 

    //name
    do
    {
        printf("Enter name : ");
        scanf(" %[^\n]",newcontact.name);                                         //read the name from user
        //validation for name call function
        if(valid_name(newcontact.name))             
        {
            printf("Enter valid name and it should contain only alphabet and spaces\n");
        }
    }while(valid_name(newcontact.name));                                          //untile the condition false or name should be valid loop will run continuesly

    //phone number
    do
    {
        printf("Enter phone number : ");
        scanf(" %s",newcontact.phone);                                           //read the phone number from user
        //validation for phone number call function
        if(valid_phone(newcontact.phone))
        {
            printf("Enter valid phone number and it should be 10 digit number\n");    

        }
    }while(valid_phone(newcontact.phone));                                       //untile the condition false or phone number should be valid loop will run continuesly

    do
    {
        printf("Enter email ID: ");
        scanf(" %s",newcontact.email);                                           //read email id from user
        //validation for name call function
        if(valid_email(newcontact.email))
        {
            printf("Enter valid email and it should contain only 1 '@' , must have .com , unique ID\n");
        }
    }while(valid_email(newcontact.email));                                       //until condition false or until user enters valid email id loop will run continously
    
    //check for duplicates before creating the contact make sure that it should be unique
    if (duplicate(addressBook, newcontact.name, newcontact.phone, newcontact.email))
    {
        printf("\n Duplicate contact found! (Same name, phone, or email already exists)\n"); 
        return;                                                                  //if duplicates found it won't create contact it will return to main function
    }
    addressBook->contacts[addressBook->contactCount++]=newcontact;               //store valid newcontact to addressBook of contact list and increment contact count
    printf("Contact added successfully\n");
}

int  searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int option;                                                                  //option declaration
    printf("\nSelect the option in which way you want to search :\n");           //user menu for searching
    printf("1. Name\n2. Phone number\n3. Email-ID\n");
    printf("Select option : ");
    scanf("%d",&option);                                                         //read option from user 
    int flag=-1;                                                                 //flag variable is used to check whether contact is found or not
    switch(option)
    {
        case 1:
        char search_name[50];                                                    //declare character string for search name to compare with addressBook of contacts name  
        printf("Enter name you want to search : ");
        scanf(" %[^\n]",search_name);                                            //read from the user                  
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            if(!(strcmp(search_name,addressBook->contacts[i].name)))             //comparing between addressBook contacts names and search name
            {
                flag = i;                                                        //updating the flag with index of contact name found
            }
        }
        break;

        case 2:
        char search_phone[50];                                                   //declare character string for search name to compare with addressBook of contacts phone number 
        printf("Enter phone number you want to search : ");                      //ask user to enter phone number
        scanf(" %s",search_phone);                                               //read from the user 
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            if(!(strcmp(search_phone,addressBook->contacts[i].phone)))           //comparing between addressBook contacts names and search phone number
            {
                flag = i;                                                        //updating the flag with index of contact phone number found
            }
        }
        break;

        case 3:
        char search_email[50];                                                  //declare character string for search name to compare with addressBook of contacts Email Id  
        printf("Enter email id you want to search : ");                         //ask user to enter email id
        scanf(" %s",search_email);                                              //read from user
        for(int i = 0;i<addressBook->contactCount;i++)
        {
            if(!(strcmp(search_email,addressBook->contacts[i].email)))          //comparing between addressBook contacts names and search email ID
            {
                flag = i;                                                       //updating the flag with index of contact phone number found
            }
        }
        break;

        default:
        printf("Invalid Option\n");                                              //Invalid option                                             
        break;
    }                                             
    return flag;                                                                //return flag to the main function
    
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */

    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to edit!\n");
        return;                                                                  // Exit the function
    }
    //calling the search function whether to check contact present or not
    printf("\nSearching contact to edit....\n");
    int index = searchContact(addressBook);                                      //if contact found search function will return index of that contact                   
    if(index!=-1)
    {
        printf("Contact is found\n");
        printf("Name: %s\nPhone: %s\nEmail: %s\n",
                addressBook->contacts[index].name,
                addressBook->contacts[index].phone,
                addressBook->contacts[index].email);
        int option;                                                              //declare the option user to select which one they want to edit
        printf("In the contact list which one do you want to edit : \n1. Name\n2. Phone Number\n3. Email Id\n");
        printf("Select option for editing : ");                                  //ask user to enter the option
        scanf("%d",&option);                                                     //read from the user
        switch(option)                                                           //based on the option perform editing
        {
            case 1:
            char edit_name[100];                                                 //declare edit name string 
            do
            {
                printf("Enter name: ");
                scanf(" %[^\n]",edit_name);                                      //read edit name string from user
                if(valid_name(edit_name))                                        //call valid_name function to validate the name
                {
                    printf("Enter valid name and it should contain only alphabet and spaces\n");
                }
            }while(valid_name(edit_name));                                       //once the name is valid loop will be terminated
            strcpy(addressBook->contacts[index].name,edit_name);                 //copy the original name with edit_name using strcpy
            break;

            case 2:
            char edit_phone[50];                                                 //declare edit phone string
            do
            {
                printf("Enter phone number : ");
                scanf(" %s",edit_phone);                                         //read input from the user
                if(valid_phone(edit_phone))                                      //call valid_phone function to validate the phone number
                {
                    printf("\nEnter valid phone number and it should be 10 digit number\n");
                }
            }while(valid_phone(edit_phone));                                     //once the phone number is valid loop will be terminated
            strcpy(addressBook->contacts[index].phone,edit_phone);               //copy the original name with edit_phone using strcpy
            break;

            case 3:
            char edit_email[50];                                                 //declare edit_email string
            do
            {
                printf("Enter email ID : ");
                scanf(" %s",edit_email);                                          //read input from user
                if(valid_email(edit_email))                                       //validate the email for that call valid_email function
                {
                    printf("\nEnter valid email\n");
                }
            }while(valid_email(edit_email));                                      //once the email is valid loop will be terminated
            strcpy(addressBook->contacts[index].email,edit_email);                //copy the original email with edit_email using strcpy
            break;

            default:
            printf("\nInvalid option\n");
            break;
        }
        //after editing contact displaying the contact details
        printf("After editing the contact in the contact list of AddressBook :\n");
        printf("Name : %s\nPhone : %s\nEmail : %s\n",
                addressBook->contacts[index].name,
                addressBook->contacts[index].phone,
                addressBook->contacts[index].email);
    }
    else
    {
        printf("\nContact is not found\n");                                        //diplay if contact is not found
    }
}


void deleteContact(AddressBook *addressBook)
{
    /* Define logic for delete contact */
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to delete!\n");
        return;
    }

    printf("\nSearching contact to delete...\n");
    int index = searchContact(addressBook);                             //call search function for delete the contact

    if (index == -1)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact found:\n");                                       //displaying the contact details
    printf("Name: %s\nPhone: %s\nEmail: %s\n",
           addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);

    // Confirm delete
    char confirm;
    printf("\nDo you really want to delete this contact? (y/n): ");
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;                                                         //return to main function
    }

    // Shift all contacts one step left
    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];       //shifting left side 
    }

    addressBook->contactCount--;                                       // Decrease the total count

    printf("\nContact deleted successfully!\n");                       //display that contact deleted 
}


   


