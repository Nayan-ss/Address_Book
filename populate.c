#include "contact.h"

// Dummy contact data
static Contact dummyContacts[] = {
    {"John Doe", "1234567890", "john@example.com", 0},
    {"Alice Smith", "0987654321", "alice@example.com", 0},
    {"Bob Johnson", "1112223333", "bob@company.com", 0},
    {"Carol White", "4445556666", "carol@company.com", 0},
    {"David Brown", "7778889999", "david@example.com", 0},
    {"Eve Davis", "6665554444", "eve@example.com", 0},
    {"Frank Miller", "3334445555", "frank@example.com", 0},
    {"Grace Wilson", "2223334444", "grace@example.com", 0},
    {"Hannah Clark", "5556667777", "hannah@example.com", 0},
    {"Ian Lewis", "8889990000", "ian@example.com", 0}
};

void populateAddressBook(AddressBook* addressBook)
{
    if (addressBook == NULL) return;
    
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        Contact contact = dummyContacts[i];
        contact.id = addressBook->nextId++;
        addressBook->contacts[addressBook->contactCount++] = contact;
    }
    
    printf("Populated address book with %d sample contacts.\n", 
           (numDummyContacts < MAX_CONTACTS) ? numDummyContacts : MAX_CONTACTS);
}