#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
  printf("Debug: Saving %d contacts...\n", addressBook->contactCount);
  FILE*fptr=fopen("contacts.txt","a");   // we have to store the numbers or contacts or details to a file then only we can access it otherwise it will be lost after running in the terminal.We need a file pointer to open the file

   if (fptr == NULL)             // NULL check is must
   {
        printf("Error opening file!\n");
        return;
    }
  fprintf(fptr,"%d\n",addressBook -> contactCount);  // store the contactCount value to the file we need %d here hence contactCount is of int type.
  for(int i=0 ; i<addressBook -> contactCount ; i++)    // Run the loop for contactCount times.
  {
     fprintf(fptr,"%s,%s,%s\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email); // Hence name ,phone no. and email are strings so we use %s format specifier
  }
  fclose(fptr);        //This is the way to close a file    // After writing it close the file.
  printf("Contacts successfully saved to contacts.txt \n");   // Just printing the message.
}

void loadContactsFromFile(AddressBook *addressBook)    // For loading contacts from the file(saved) to the addressBook. // Hence there is already a file saved using the savetofiles function so we have to load that here inculding the contactCount that is the no. of contacts in the file.
{
    FILE*fptr = fopen("contacts.txt","r");     // we have to open the fil in read mode hence the file is already saved so now we have to only read it.

    if (fptr == NULL)        // NULL check is must.
    {
        printf("No existing contacts found. Starting fresh.\n");
        addressBook->contactCount = 0;
        return;
    }

    fscanf(fptr,"%d\n", &addressBook -> contactCount);    // we have to get the contactCount or no. of contacts from the saved files to the addressBook // So read the contactCount using %d and & hence contactCount is of int type// Storing. //\n is given after %d to not read or skipping the new line after the contactCount  // Now file is automatically points  towards the next first character.

    for(int i=0; i<addressBook -> contactCount ; i++)   // Storing the contacts from the file to the array of structures // Use a for loop till contactCount to read the contacts
    {
    fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook -> contacts[i].name,addressBook -> contacts[i].phone,addressBook -> contacts[i].email);       // we have to read the name hence it is a string so use selective scanf and when we use selective scanf read until , coz name is only uptot ther %s reads until newline. // we do not need to specify the & sign hence it is a string , string's name itself represents the base address // After each selective scanf give "," hence after readidn name , phone the file points to the "," so inorder to skip that we need to give "," in fscanf itself // for email it should read until newline \n // After store everything to name,phone and email in adressBook or load there
    }
    fclose(fptr);            // After readin the file close the file
}

