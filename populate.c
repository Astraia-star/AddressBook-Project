#include "contact.h"
// Dummy contact data
static Contact dummyContacts[] = {                    // we are using static i.e this variable is visible only in this file internal linkage i.e only visible in this populate.c // dummyContacts[] is an array // Array of 10 structures // Initially we want to copy this to contacts array
    {"John Doe", "1234567890", "john@example.com"},     // one structure.....
    {"Alice Smith", "0987654321", "alice@example.com"},
    {"Bob Johnson", "1112223333", "bob@company.com"},
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}           //......Tenth structure
};

void populateAddressBook(AddressBook* addressBook)
{
    int size = sizeof(dummyContacts) / sizeof(dummyContacts[0]);      // Finding size of dummy contacts array.
    for (int i = 0; i < size;i++ )                                    // Starting for loop to copy the contents from dummy contacts array to contacts array
    {
        addressBook->contacts[i] = dummyContacts[i];        //we have to copy to original array so use arrowmark// arrow mark are used hence pointers(*) are used to pass the argumrnt in void function.
        (addressBook->contactCount)++;                      // Increment contactcount to add each contact.
    }
}
