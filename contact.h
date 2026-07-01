#ifndef CONTACT_H    // Prototype is in contact.h file // if not defined create file CONTACT
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {               // structure  // typedef is used to give aliased  name or another name for datatype
    char name[50];              // GV will be present initially
    char phone[20];
    char email[50];
} Contact;                      // Datatype of the structure or name is Contact  // so if we want to access the elements we have to use the "contact" as the datatype or name 

typedef struct {
    Contact contacts[MAX_CONTACTS]; //This is the 1st memeber of this structure // Array of 100 structure(name,phone no., email id...) with datatype as Contact  //  There are 100 structs i.e  Contact contacts[100]  // That means we can store maximum of 100 students or persons information
    int contactCount;           // To increment each contact when we add til 100. Maximum 100 students we can store
} AddressBook;           // Datatype is AddressBook or name of this structure is AddressBook // so if we want to access that structure array(S1,S2..) of contacts then we have to use datatype as AddressBook

void createContact(AddressBook *addressBook);               // Function Prototypes // 1st function create contact
void searchContact(AddressBook *addressBook);               // 2nd Function Searchcontact // search by name,phone no, or email id. // if name is present print the details else print the error message
void editContact(AddressBook *addressBook);                 // This calls the edit contact function.
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

#endif     // ending
