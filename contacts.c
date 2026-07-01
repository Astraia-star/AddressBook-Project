#include <stdio.h>         // In contact.c file we write the logic of the functions in switch // i.e Function definiton is done here.
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


// Function to get valid 10-digit phone number
void getValidPhone(char *phone) {
    int valid = 0;
    while (!valid) {
        printf("Enter phone number (10 digits): ");
        scanf(" %[^\n]", phone);

        // Check if phone has exactly 10 digits
        int len = strlen(phone);
        valid = 1;
        if (len != 10) valid = 0;
        for (int i = 0; i < len && valid; i++) {
            if (phone[i] < '0' || phone[i] > '9')
                valid = 0;
        }

        if (!valid)
            printf(" Invalid phone number. It must be 10 digits only.\nPlease re-enter.\n");
    }
}

// Function to get valid email containing '@'
void getValidEmail(char *email) {
    int valid = 0;
    while (!valid) {
        printf("Enter email id: ");
        scanf(" %[^\n]", email);

        // Check if email contains '@'
        if (strchr(email, '@') != NULL)
            valid = 1;
        else
            printf(" Invalid email. It must contain '@'. Please re-enter.\n");
    }
}


void listContacts(AddressBook *addressBook, int sortCriteria)     // Initially to list contacts from the dummyContacts array that we have stored to original array
{
    // Sort contacts based on the chosen criteria
    for(int i=0; i<addressBook->contactCount; i++)                 // The loop should run for the size of the dummyContacts array(Initially)
    {
        printf("%s %s %s\n" , addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);          // Accesing each eleemnts in the dummyContacts array(initially)
    }
    
}


void initialize(AddressBook *addressBook)          // Hence we are passing the address when we call the initialise function so here *(pointer) should be used
{                                           
    addressBook->contactCount = 0;                 //This contactcount variable eill indicate how many contacts I have saved in my addressbook// contactcount should be initialised to 0
   // populateAddressBook(addressBook);             // This is just here to know how this works in dummy contacts then after the full program we will comment this. // Commente this line after loading the new contacts
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);     // Uncomment this after commenting populateAddressBook
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


int check_phone(char*phone,AddressBook*addressBook)    // Function definition of check_phone // Collecting address of phone no. entered and the adressBook to check the entered phone no.s in it.// AddressBook is the datatype of addressBook
{
    for(int i = 0; i< addressBook -> contactCount; i++)     // checking all the array elements or phone numbers in the array of structures
    {
       if(strcmp(phone,addressBook -> contacts[i].phone)==0)  // Checking if the entered phone number is there in the array of structures
      {
        return 1;               // retrun 1 if the number is present among the array elements
      }
    }
    return 0;                  // return 0 if the enetered no. is not present among the array elements.
}

int check_email(char*email,AddressBook*addressBook)      // Funtion definition of check_email // Collecting address of email entered and the addressBook address // AddressBook is the dataype of addressBook
{
  for(int i= 0; i< addressBook -> contactCount ; i++)          // Checking for all the emails in the array of structures
  {
      if(strcmp(email,addressBook -> contacts[i].email)==0)      // Checking if the netered email is present among the array of structures
      {
         return 1;     // return 1 if email is present in array of structures or addressBook
      }
  }
  return 0;          // retrun 0 if email is not present amonhg array of structures
} 
void createContact(AddressBook *addressBook)          //To add new contacts // Name can be same but phine no. and email id should be different
{
	/* Define the logic to create a Contacts */

  char name[20];
  char phone[50];
  char email[50];
  int res;        // first declare res here in this function.
  int result;    // first declare result in this function.

  printf("Enter the name : ");
  scanf(" %[^\n]",name);
  do                              // do-while loop for checking the number
  {
    /*printf("Enter the phone no. : ");
    scanf(" %[^\n]",phone);*/

    getValidPhone(phone);  // comment the above and give it like this.

    res = check_phone(phone,addressBook);       // Function call to check if the entered new phone no. exists // Passing the address of the phone no. and the addressBook hence we need to check all the phone numbers in the addressBook // int res to store the return value
    if(res==1)  
    {
     printf("The phone number is already present\n");      // print this if number is already present
    }
  }
    while(res==1);      // As long as the res==1 we need to continue that // that means if the user entered the same no. again angain then we have to print the error message
  do
   {
      //printf("Enter the email id : ");
      //scanf(" %[^\n]",email);

      getValidEmail(email);     // Comment the above and give it like this

      result = check_email(email,addressBook);       // Function call to check if the entered email is present in array of structures i.e addressBook // Passing the address  of the entered email and addressBook array
      if(res==1)
      {
        printf("The email id is already present\n");   // print this mesage if email is already present in the addressBook
      }
   }
   while(res==1);    // As long as res==1 print this i.e whenever the user enters the same email prints this message 

   strcpy(addressBook -> contacts[addressBook -> contactCount].name,name); // if name is diffreent adding it to the array of structures by copying // to the next index of contactCount
   strcpy(addressBook -> contacts[addressBook -> contactCount].phone,phone);  // if phone no. is different add it to the arary of structure or addressBook // " "
   strcpy(addressBook -> contacts[addressBook -> contactCount].email,email); // if the email is diffrent add it to the array of structures or addressBook // " "

   (addressBook -> contactCount)++;  // Incrementing contactCount to store new details.6
}

void searchContact(AddressBook *addressBook)    // searchContact function definiton
{
    /* Define the logic for search */

    int option,flag = 0;               
    char name[20];
    printf("1.search by name\n2.search by phone no.\n3.search by email id");   // search by name ,phone no. or email id
    printf("Enter the option : ");                                             // Enter the option number
    scanf("%d",&option);

    switch(option)                 // Option to search from name,phone no. or email id
    {
        case 1 : printf("Enter the name : ");           // Entering name
                 scanf(" %[^\n]",name);      //Give space after " in scanf // Reading name from user   // hence name is declared as char array so just passing the name itself is enough hence it is the base address.
                 for(int i=0; i<addressBook -> contactCount;i++)        // Checking the entered name with the names inside the array of structures // contactCount in addressBook is first 0 then it gets incremented and checks with the each index position.
                {
                  if(strcmp(name,addressBook->contacts[i].name)==0)     // Comparing the entered name and the name inside the array of structures are equal // if it is equal to 0 then it is prresent . 
                  {
                    flag = 1;                                       // Making flag variable as 1 if the name found.  
                    printf("%s %s %s\n", addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);         // if present print all the details from the array of structures.
                  }
                  /*else .............// We should not do this hence it only checks the first element and if it is not matching then it suddenly prints the error message , it should not happen instead it should check the next names too. So for that we use a flag variable and also print the error message outside the loop.
                  {
                    printf("Name is not present\n");
                  }*/
                }
                if(flag == 0)                    // This will execute if name is not found or present in array of structures
                {
                    printf("Name is not present\n");
                }

                  
     }
}

void editContact(AddressBook *addressBook)           // To edit the phone no. or email or name  // same procedure first search by name ,phone no. or email id (to know which contact should be edited)then asking the user which should update(name,phone no. or email or all the details).
{
	/* Define the logic for Editcontact */

  int option,flag =0,index = -1,choice;         // Hence we should know the index position to edit the details so we are using a varible name index     // Almost same procedure as in search contacts function. // "choice" is to which get edited
  char name[20];
  char phone[50];
  char email[50];
  printf("1.select by name.\n2.select by phone no\n3.select by email id\n");  // selecting by options
  printf("Enter the option : ");
  scanf("%d",&option);
  
  switch(option)              // Each case labels for each options (name,phone no. and email id) under switch
  {
    case 1 :
             printf("Enter the name : ");   // when it is option 1 we should read the name from the user//Enter the name to be searched
             scanf(" %[^\n]",name);         // Taking name input from user
             for(int i=0 ; i<addressBook->contactCount;i++)
             {
                if(strcmp(name,addressBook -> contacts[i].name) == 0)       // checking if the name is there in the array of structures
                {
                   index = i; // Update the index as i if the name is found on array of structures to edit the details at the particular index position // But if there are 2 same names then we have to know which should edit so we should print the name with the index values
                     printf("%d %s %s %s\n", i, addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);    // print every same names which are matching to our entered name along with the index number.
                }
             }
             printf("Enter the index : ");
             scanf("%d", &index);        // To know which should edit // The user can enter the index position displayed in the screen and edit the details corresponding to it.
             if(index != -1)
             {
                printf("1.Edit name\n2.Edit the phone no.\n3.Edit the email id\n4.Edit all the details\n");
                printf("Enter the choice : ");
                scanf("%d",&choice);      // selecting num/options from first printf

                switch(choice)            // switch case options to edit each dtails or the area we want
                {
                   case 1:
                          printf("Enter the new name : ");
                          scanf(" %[^\n]",name);

                          strcpy(addressBook -> contacts[index].name,name);    // we should copy the new name to the old name so we use strcpy (string copy) , the first is the destination and the second is the source destination is the index position in the array of structures or strutured array with the particular index position.
                          break;
                   case 2:
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);                    // should use underscore instead of space

                          strcpy(addressBook -> contacts[index].phone,phone);           // Copying new phone no. to structured array  // Destination should be first // copying to the same index
                          break;
                  case 3:
                         printf("Enter the new email id : ");                        
                         scanf(" %[^\n]",email);                     // should use underscore instead of space
                         
                         strcpy(addressBook -> contacts[index].email,email);          // Copying new email id to the the array of structures  // Destination should be first // copying to the same index
                         break;
                  case 4:
                          printf("Enter the new name : ");        // Edit all details
                          scanf(" %[^\n]",name);
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);
                          printf("Enter the new email id : ");                        
                          scanf(" %[^\n]",email);
                          strcpy(addressBook -> contacts[index].name,name);
                          strcpy(addressBook -> contacts[index].phone,phone);
                          strcpy(addressBook -> contacts[index].email,email);
                          break;

                                
                }
             }
    break;     
    
    case 2:
           printf("Enter the phone no : ");
           scanf(" %[^\n]", phone);
           for(int i = 0; i<addressBook -> contactCount;i++)
           {
              if(strcmp(phone,addressBook -> contacts[i].phone)==0)
              {
                  printf("%d %s %s %s\n",i,addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
              }
           }

           printf("Enter the index : ");
             scanf("%d", &index);        // To know which should edit // The user can enter the index position displayed in the screen and edit the details corresponding to it.
             if(index != -1)
             {
                printf("1.Edit name\n2.Edit the phone no.\n3.Edit the email id\n4.Edit all the details\n");
                printf("Enter the choice : ");
                scanf("%d",&choice);      // selecting num/options from first printf

                switch(choice)            // switch case options to edit each dtails or the area we want
                {
                   case 1:
                          printf("Enter the new name : ");
                          scanf(" %[^\n]",name);

                          strcpy(addressBook -> contacts[index].name,name);    // we should copy the new name to the old name so we use strcpy (string copy) , the first is the destination and the second is the source destination is the index position in the array of structures or strutured array with the particular index position.
                          break;
                   case 2:
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);                    // should use underscore instead of space

                          strcpy(addressBook -> contacts[index].phone,phone);           // Copying new phone no. to structured array  // Destination should be first // copying to the same index
                          break;
                  case 3:
                         printf("Enter the new email id : ");                        
                         scanf(" %[^\n]",email);                     // should use underscore instead of space
                         
                         strcpy(addressBook -> contacts[index].email,email);          // Copying new email id to the the array of structures  // Destination should be first // copying to the same index
                         break;
                  case 4:
                          printf("Enter the new name : ");         // Edit all details
                          scanf(" %[^\n]",name);
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);
                          printf("Enter the new email id : ");                        
                          scanf(" %[^\n]",email);
                          strcpy(addressBook -> contacts[index].name,name);
                          strcpy(addressBook -> contacts[index].phone,phone);
                          strcpy(addressBook -> contacts[index].email,email);
                          break;       
                                
                }
             }
    break;     

    case 3:
           printf("Enter the email id : ");
           scanf(" %[^\n]",email);
           for(int i = 0 ; i < addressBook -> contactCount ; i++)
           {
              if(strcmp(email,addressBook->contacts[i].email)==0)
              {
                printf("%d %s %s %s",i,addressBook-> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);
              }
           }

           printf("Enter the index : ");
             scanf("%d", &index);        // To know which should edit // The user can enter the index position displayed in the screen and edit the details corresponding to it.
             if(index != -1)
             {
                printf("1.Edit name\n2.Edit the phone no.\n3.Edit the email id\n4.Edit all details :\n");
                printf("Enter the choice : ");
                scanf("%d",&choice);      // selecting num/options from first printf

                switch(choice)            // switch case options to edit each dtails or the area we want
                {
                   case 1:
                          printf("Enter the new name : ");
                          scanf(" %[^\n]",name);

                          strcpy(addressBook -> contacts[index].name,name);    // we should copy the new name to the old name so we use strcpy (string copy) , the first is the destination and the second is the source destination is the index position in the array of structures or strutured array with the particular index position.
                          break;
                   case 2:
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);                    // should use underscore instead of space

                          strcpy(addressBook -> contacts[index].phone,phone);           // Copying new phone no. to structured array  // Destination should be first // copying to the same index
                          break;
                  case 3:
                         printf("Enter the new email id : ");                        
                         scanf(" %[^\n]",email);                     // should use underscore instead of space
                         
                         strcpy(addressBook -> contacts[index].email,email);          // Copying new email id to the the array of structures  // Destination should be first // copying to the same index
                         break;
                  case 4:
                          printf("Enter the new name : ");         // Edit all details
                          scanf(" %[^\n]",name);
                          printf("Enter the new number : ");
                          scanf(" %[^\n]",phone);
                          printf("Enter the new email id : ");                        
                          scanf(" %[^\n]",email);
                          strcpy(addressBook -> contacts[index].name,name);
                          strcpy(addressBook -> contacts[index].phone,phone);
                          strcpy(addressBook -> contacts[index].email,email);
                          break;              
                }
              }
              break;
  }

}

void deleteContact(AddressBook *addressBook)    // Deleting a contact // Replace with the next element in the next index hence it is an array // In array we can not delete one element
{
	/* Define the logic for deletecontact */

  int option,flag =0,index = -1,choice;         // Hence we should know the index position to delete the details so we are using a varible name index     // Almost same procedure as in search contacts function. // "choice" is to which should  get deleted
  char name[20];
  char phone[50]; 
  char email[50];
  printf("1.select by name.\n2.select by phone no.\n3.select by email id\n");  // selecting by options
  printf("Enter the option : ");
  scanf("%d",&option);
  
  switch(option)              // Each case labels for each options (name,phone no. and email id) under switch
  {
    case 1 :
             printf("Enter the name : ");   // when it is option 1 we should read the name from the user//Enter the name to be searched
             scanf(" %[^\n]",name);         // Taking name input from user
             for(int i=0 ; i<addressBook->contactCount;i++)
             {
                if(strcmp(name,addressBook -> contacts[i].name) == 0)       // checking if the name is there in the array of structures
                {
                     index = i; // Update the index as i if the name is found on array of structures to delete the details at the particular index position // But if there are 2 same names then we have to know which should delete so we should print the name with the index values.
                     printf("%d %s %s %s\n", i, addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);    // print every same names which are matching to our entered name along with the index number.
                }
             }
             printf("Enter the index : ");
             scanf("%d", &index);        // To know which should delete // The user can enter the index position displayed in the screen and delete the details corresponding to it.
             if(index != -1)             // If index is not equal to -1 then we should take one for loop then the ith index element should be replaced by (i+1) th element and it should continue till contactCount times // Here i should assign to the index value we found
             {
                 for(int i = index; i < addressBook -> contactCount; i++)
                 {
                     addressBook -> contacts[i] = addressBook -> contacts[i+1]; // addressBook of "i th" element is getting replaced by addressBook of "i+1" th element
                 }
                 (addressBook -> contactCount)--;      // Decrement contact count in the addressBook after deleting each contact
             }  
             break;
    case 2 :
            printf("Enter the phone no. : ");              // When the user prefers phone number
            scanf(" %[^\n]",phone);
            for(int i=0 ; i < addressBook->contactCount;i++)
            {
                if(strcmp(phone,addressBook -> contacts[i].phone)==0)  // compare the user input phone number and phone number in array of structures.
                {
                    printf("%d %s %s %s\n" , i,addressBook -> contacts[i].name,addressBook -> contacts[i].phone, addressBook -> contacts[i].email);    // if present print all these details.
                }
            } 
            printf("Enter the index : ");
             scanf("%d", &index);        // To know which should delete // The user can enter the index position displayed in the screen and delete the details corresponding to it.
             if(index != -1)             // If index is not equal to -1 then we should take one for loop then the ith index element should be replaced by (i+1) th element and it should continue till contactCount times // Here i should assign to the index value we found
             {
                 for(int i = index; i < addressBook -> contactCount; i++)
                 {
                     addressBook -> contacts[i] = addressBook -> contacts[i+1]; // addressBook of "i th" element is getting replaced by addressBook of "i+1" th element
                 }
                 (addressBook -> contactCount)--;      // Decrement contact count in the addressBook after deleting each contact
             }  
             break;
    case 3:
            printf("Enter the email id : ");                   // when the user prefers email id 
            scanf(" %[^\n]",email);
            for(int i = 0 ; i < addressBook->contactCount;i++)
            {
                if(strcmp(email,addressBook -> contacts[i].email)==0)          // checking if the input email id is present i array of structures
                {
                   printf("%d %s %s %s",i,addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);   // if present print all the details
                }
            }   
            printf("Enter the index : ");
             scanf("%d", &index);        // To know which should delete // The user can enter the index position displayed in the screen and delete the details corresponding to it.
             if(index != -1)             // If index is not equal to -1 then we should take one for loop then the ith index element should be replaced by (i+1) th element and it should continue till contactCount times // Here i should assign to the index value we found
             {
                 for(int i = index; i < addressBook -> contactCount; i++)
                 {
                     addressBook -> contacts[i] = addressBook -> contacts[i+1]; // addressBook of "i th" element is getting replaced by addressBook of "i+1" th element
                 }
                 (addressBook -> contactCount)--;      // Decrement contact count in the addressBook after deleting each contact
             }  
             break;


  }
}


   

