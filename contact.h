#ifndef CONTACT_H
#define CONTACT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LEN 49
#define MAX_PHONE_LEN 19
#define MAX_EMAIL_LEN 49
#define MAX_INPUT_LEN 100

// Return codes for functions
#define SUCCESS 0
#define ERROR_INVALID_INPUT -1
#define ERROR_NOT_FOUND -2
#define ERROR_FULL -3
#define ERROR_FILE_IO -4
#define ERROR_MEMORY -5

typedef struct {
    char name[MAX_NAME_LEN + 1];
    char phone[MAX_PHONE_LEN + 1];
    char email[MAX_EMAIL_LEN + 1];
    int id;  // Unique identifier for each contact
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
    int nextId;  // For generating unique IDs
} AddressBook;

// Core functions
int createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
int editContact(AddressBook *addressBook);
int deleteContact(AddressBook *addressBook);
int listContacts(AddressBook *addressBook);
int initialize(AddressBook *addressBook);

// File operations
int saveContactsToFile(AddressBook *addressBook);
int loadContactsFromFile(AddressBook *addressBook);

// Utility functions
int validateName(const char *name);
int validatePhone(const char *phone);
int validateEmail(const char *email);
void sanitizeInput(char *input);
void clearInputBuffer(void);
int getInput(char *buffer, size_t size, const char *prompt);
int caseInsensitiveStrstr(const char *haystack, const char *needle);
void sortContacts(AddressBook *addressBook, int sortBy);
void displayContact(const Contact *contact);
int findContactById(AddressBook *addressBook, int id);
int findContactByName(AddressBook *addressBook, const char *name);
int findContactByPhone(AddressBook *addressBook, const char *phone);
int findContactByEmail(AddressBook *addressBook, const char *email);

#endif
