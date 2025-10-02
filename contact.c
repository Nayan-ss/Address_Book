#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// Utility functions
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int getInput(char *buffer, size_t size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    // Remove newline character
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    
    return SUCCESS;
}

void sanitizeInput(char *input) {
    if (input == NULL) return;
    
    // Remove leading and trailing whitespace
    char *start = input;
    char *end = input + strlen(input) - 1;
    
    while (isspace((unsigned char)*start)) start++;
    while (end > start && isspace((unsigned char)*end)) end--;
    
    *(end + 1) = '\0';
    
    // Move sanitized string to beginning
    if (start != input) {
        memmove(input, start, end - start + 2);
    }
}

int validateName(const char *name) {
    if (name == NULL || strlen(name) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(name) > MAX_NAME_LEN) {
        return ERROR_INVALID_INPUT;
    }
    
    // Check if name contains only letters, spaces, hyphens, and apostrophes
    for (int i = 0; name[i]; i++) {
        if (!isalpha(name[i]) && name[i] != ' ' && name[i] != '-' && name[i] != '\'') {
            return ERROR_INVALID_INPUT;
        }
    }
    
    return SUCCESS;
}

int validatePhone(const char *phone) {
    if (phone == NULL || strlen(phone) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(phone) > MAX_PHONE_LEN) {
        return ERROR_INVALID_INPUT;
    }
    
    // Check if phone contains only digits, spaces, hyphens, parentheses, and plus
    for (int i = 0; phone[i]; i++) {
        if (!isdigit(phone[i]) && phone[i] != ' ' && phone[i] != '-' && 
            phone[i] != '(' && phone[i] != ')' && phone[i] != '+') {
            return ERROR_INVALID_INPUT;
        }
    }
    
    // Count digits
    int digitCount = 0;
    for (int i = 0; phone[i]; i++) {
        if (isdigit(phone[i])) {
            digitCount++;
        }
    }
    
    // Phone should have 7-15 digits
    if (digitCount < 7 || digitCount > 15) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

int validateEmail(const char *email) {
    if (email == NULL || strlen(email) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(email) > MAX_EMAIL_LEN) {
        return ERROR_INVALID_INPUT;
    }
    
    // Basic email validation
    int atCount = 0;
    int dotCount = 0;
    int atPosition = -1;
    
    for (int i = 0; email[i]; i++) {
        if (email[i] == '@') {
            atCount++;
            atPosition = i;
        } else if (email[i] == '.') {
            dotCount++;
        } else if (!isalnum(email[i]) && email[i] != '.' && email[i] != '@' && 
                   email[i] != '_' && email[i] != '-') {
            return ERROR_INVALID_INPUT;
        }
    }
    
    // Must have exactly one @ and at least one dot after @
    if (atCount != 1 || dotCount == 0 || atPosition == 0 || 
        atPosition == strlen(email) - 1 || 
        strchr(email + atPosition, '.') == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

int caseInsensitiveStrstr(const char *haystack, const char *needle) {
    if (haystack == NULL || needle == NULL) return 0;
    
    size_t needleLen = strlen(needle);
    size_t haystackLen = strlen(haystack);
    
    if (needleLen > haystackLen) return 0;
    
    for (size_t i = 0; i <= haystackLen - needleLen; i++) {
        int match = 1;
        for (size_t j = 0; j < needleLen; j++) {
            if (tolower(haystack[i + j]) != tolower(needle[j])) {
                match = 0;
                break;
            }
        }
        if (match) return 1;
    }
    return 0;
}

void displayContact(const Contact *contact) {
    if (contact == NULL) return;
    
    printf("ID: %d\n", contact->id);
    printf("Name: %s\n", contact->name);
    printf("Phone: %s\n", contact->phone);
    printf("Email: %s\n", contact->email);
    printf("------------------------\n");
}

void sortContacts(AddressBook *addressBook, int sortBy) {
    if (addressBook == NULL || addressBook->contactCount <= 1) return;
    
    for (int i = 1; i < addressBook->contactCount; i++) {
        int flag = 1;
        for (int j = 0; j < (addressBook->contactCount - i); j++) {
            int shouldSwap = 0;
            
            switch (sortBy) {
                case 1: // Sort by name
                    shouldSwap = strcasecmp(addressBook->contacts[j].name, 
                                          addressBook->contacts[j+1].name) > 0;
                    break;
                case 2: // Sort by phone
                    shouldSwap = strcmp(addressBook->contacts[j].phone, 
                                       addressBook->contacts[j+1].phone) > 0;
                    break;
                case 3: // Sort by email
                    shouldSwap = strcasecmp(addressBook->contacts[j].email, 
                                          addressBook->contacts[j+1].email) > 0;
                    break;
                default:
                    return;
            }
            
            if (shouldSwap) {
                flag = 0;
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
        
        if (flag) break;
    }
}

int findContactById(AddressBook *addressBook, int id) {
    if (addressBook == NULL) return -1;
    
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (addressBook->contacts[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findContactByName(AddressBook *addressBook, const char *name) {
    if (addressBook == NULL || name == NULL) return -1;
    
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (caseInsensitiveStrstr(addressBook->contacts[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int findContactByPhone(AddressBook *addressBook, const char *phone) {
    if (addressBook == NULL || phone == NULL) return -1;
    
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strstr(addressBook->contacts[i].phone, phone) != NULL) {
            return i;
        }
    }
    return -1;
}

int findContactByEmail(AddressBook *addressBook, const char *email) {
    if (addressBook == NULL || email == NULL) return -1;
    
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (caseInsensitiveStrstr(addressBook->contacts[i].email, email)) {
            return i;
        }
    }
    return -1;
}

// Core functions
int initialize(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    addressBook->contactCount = 0;
    addressBook->nextId = 1;
    
    // Load contacts from file
    int result = loadContactsFromFile(addressBook);
    if (result != SUCCESS && result != ERROR_FILE_IO) {
        return result;
    }
    
    // If no contacts loaded, populate with dummy data
    if (addressBook->contactCount == 0) {
        populateAddressBook(addressBook);
    }
    
    return SUCCESS;
}

int createContact(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Error: Maximum number of contacts reached (%d).\n", MAX_CONTACTS);
        return ERROR_FULL;
    }
    
    Contact newContact;
    char input[MAX_INPUT_LEN];
    
    // Get and validate name
    do {
        if (getInput(input, sizeof(input), "Enter name: ") != SUCCESS) {
            printf("Error reading input.\n");
            return ERROR_INVALID_INPUT;
        }
        sanitizeInput(input);
        
        if (validateName(input) != SUCCESS) {
            printf("Invalid name. Please enter a valid name (letters, spaces, hyphens, apostrophes only).\n");
        }
    } while (validateName(input) != SUCCESS);
    
    strncpy(newContact.name, input, MAX_NAME_LEN);
    newContact.name[MAX_NAME_LEN] = '\0';
    
    // Get and validate phone
    do {
        if (getInput(input, sizeof(input), "Enter phone number: ") != SUCCESS) {
            printf("Error reading input.\n");
            return ERROR_INVALID_INPUT;
        }
        sanitizeInput(input);
        
        if (validatePhone(input) != SUCCESS) {
            printf("Invalid phone number. Please enter a valid phone number (7-15 digits).\n");
        }
    } while (validatePhone(input) != SUCCESS);
    
    strncpy(newContact.phone, input, MAX_PHONE_LEN);
    newContact.phone[MAX_PHONE_LEN] = '\0';
    
    // Get and validate email
    do {
        if (getInput(input, sizeof(input), "Enter email: ") != SUCCESS) {
            printf("Error reading input.\n");
            return ERROR_INVALID_INPUT;
        }
        sanitizeInput(input);
        
        if (validateEmail(input) != SUCCESS) {
            printf("Invalid email. Please enter a valid email address.\n");
        }
    } while (validateEmail(input) != SUCCESS);
    
    strncpy(newContact.email, input, MAX_EMAIL_LEN);
    newContact.email[MAX_EMAIL_LEN] = '\0';
    
    // Assign unique ID
    newContact.id = addressBook->nextId++;
    
    // Add to address book
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;
    
    printf("Contact created successfully with ID: %d\n", newContact.id);
    return SUCCESS;
}

int searchContact(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    if (addressBook->contactCount == 0) {
        printf("No contacts found.\n");
        return SUCCESS;
    }
    
    int choice;
    char query[MAX_INPUT_LEN];
    int found = 0;
    
    printf("Search by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return ERROR_INVALID_INPUT;
    }
    clearInputBuffer();
    
    if (choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return ERROR_INVALID_INPUT;
    }
    
    const char *prompts[] = {"Enter name to search: ", "Enter phone to search: ", "Enter email to search: "};
    
    if (getInput(query, sizeof(query), prompts[choice - 1]) != SUCCESS) {
        printf("Error reading input.\n");
        return ERROR_INVALID_INPUT;
    }
    sanitizeInput(query);
    
    printf("\nSearch Results:\n");
    printf("================\n");
    
    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        
        switch (choice) {
            case 1:
                match = caseInsensitiveStrstr(addressBook->contacts[i].name, query);
                break;
            case 2:
                match = strstr(addressBook->contacts[i].phone, query) != NULL;
                break;
            case 3:
                match = caseInsensitiveStrstr(addressBook->contacts[i].email, query);
                break;
        }
        
        if (match) {
            displayContact(&addressBook->contacts[i]);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No contacts found matching your search.\n");
    }
    
    return SUCCESS;
}

int editContact(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    if (addressBook->contactCount == 0) {
        printf("No contacts to edit.\n");
        return SUCCESS;
    }
    
    int choice;
    char query[MAX_INPUT_LEN];
    int contactIndex = -1;
    
    printf("Find contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. ID\n");
    printf("Enter your choice: ");
    
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return ERROR_INVALID_INPUT;
    }
    clearInputBuffer();
    
    if (choice < 1 || choice > 4) {
        printf("Invalid choice.\n");
        return ERROR_INVALID_INPUT;
    }
    
    if (choice == 4) {
        int id;
        printf("Enter contact ID: ");
        if (scanf("%d", &id) != 1) {
            clearInputBuffer();
            printf("Invalid ID.\n");
            return ERROR_INVALID_INPUT;
        }
        clearInputBuffer();
        contactIndex = findContactById(addressBook, id);
    } else {
        const char *prompts[] = {"Enter name to search: ", "Enter phone to search: ", "Enter email to search: "};
        
        if (getInput(query, sizeof(query), prompts[choice - 1]) != SUCCESS) {
            printf("Error reading input.\n");
            return ERROR_INVALID_INPUT;
        }
        sanitizeInput(query);
        
        switch (choice) {
            case 1:
                contactIndex = findContactByName(addressBook, query);
                break;
            case 2:
                contactIndex = findContactByPhone(addressBook, query);
                break;
            case 3:
                contactIndex = findContactByEmail(addressBook, query);
                break;
        }
    }
    
    if (contactIndex == -1) {
        printf("Contact not found.\n");
        return ERROR_NOT_FOUND;
    }
    
    printf("Contact found:\n");
    displayContact(&addressBook->contacts[contactIndex]);
    
    char input[MAX_INPUT_LEN];
    Contact *contact = &addressBook->contacts[contactIndex];
    
    // Edit name
    printf("Enter new name (or press Enter to keep current): ");
    if (getInput(input, sizeof(input), "") == SUCCESS && strlen(input) > 0) {
        sanitizeInput(input);
        if (validateName(input) == SUCCESS) {
            strncpy(contact->name, input, MAX_NAME_LEN);
            contact->name[MAX_NAME_LEN] = '\0';
        } else {
            printf("Invalid name format. Keeping current name.\n");
        }
    }
    
    // Edit phone
    printf("Enter new phone (or press Enter to keep current): ");
    if (getInput(input, sizeof(input), "") == SUCCESS && strlen(input) > 0) {
        sanitizeInput(input);
        if (validatePhone(input) == SUCCESS) {
            strncpy(contact->phone, input, MAX_PHONE_LEN);
            contact->phone[MAX_PHONE_LEN] = '\0';
        } else {
            printf("Invalid phone format. Keeping current phone.\n");
        }
    }
    
    // Edit email
    printf("Enter new email (or press Enter to keep current): ");
    if (getInput(input, sizeof(input), "") == SUCCESS && strlen(input) > 0) {
        sanitizeInput(input);
        if (validateEmail(input) == SUCCESS) {
            strncpy(contact->email, input, MAX_EMAIL_LEN);
            contact->email[MAX_EMAIL_LEN] = '\0';
        } else {
            printf("Invalid email format. Keeping current email.\n");
        }
    }
    
    printf("Contact updated successfully!\n");
    return SUCCESS;
}

int deleteContact(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    if (addressBook->contactCount == 0) {
        printf("No contacts to delete.\n");
        return SUCCESS;
    }
    
    int choice;
    char query[MAX_INPUT_LEN];
    int contactIndex = -1;
    
    printf("Find contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("4. ID\n");
    printf("Enter your choice: ");
    
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return ERROR_INVALID_INPUT;
    }
    clearInputBuffer();
    
    if (choice < 1 || choice > 4) {
        printf("Invalid choice.\n");
        return ERROR_INVALID_INPUT;
    }
    
    if (choice == 4) {
        int id;
        printf("Enter contact ID: ");
        if (scanf("%d", &id) != 1) {
            clearInputBuffer();
            printf("Invalid ID.\n");
            return ERROR_INVALID_INPUT;
        }
        clearInputBuffer();
        contactIndex = findContactById(addressBook, id);
    } else {
        const char *prompts[] = {"Enter name to search: ", "Enter phone to search: ", "Enter email to search: "};
        
        if (getInput(query, sizeof(query), prompts[choice - 1]) != SUCCESS) {
            printf("Error reading input.\n");
            return ERROR_INVALID_INPUT;
        }
        sanitizeInput(query);
        
        switch (choice) {
            case 1:
                contactIndex = findContactByName(addressBook, query);
                break;
            case 2:
                contactIndex = findContactByPhone(addressBook, query);
                break;
            case 3:
                contactIndex = findContactByEmail(addressBook, query);
                break;
        }
    }
    
    if (contactIndex == -1) {
        printf("Contact not found.\n");
        return ERROR_NOT_FOUND;
    }
    
    printf("Contact to delete:\n");
    displayContact(&addressBook->contacts[contactIndex]);
    
    char confirm;
    printf("Are you sure you want to delete this contact? (y/N): ");
    if (scanf(" %c", &confirm) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return ERROR_INVALID_INPUT;
    }
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return SUCCESS;
    }
    
    // Shift contacts to fill the gap
    for (int i = contactIndex; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    
    addressBook->contactCount--;
    printf("Contact deleted successfully!\n");
    
    return SUCCESS;
}

int listContacts(AddressBook *addressBook) {
    if (addressBook == NULL) return ERROR_INVALID_INPUT;
    
    if (addressBook->contactCount == 0) {
        printf("No contacts found.\n");
        return SUCCESS;
    }
    
    int choice;
    printf("Sort by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input.\n");
        return ERROR_INVALID_INPUT;
    }
    clearInputBuffer();
    
    if (choice < 1 || choice > 3) {
        printf("Invalid choice. Displaying unsorted list.\n");
        choice = 1; // Default to name sorting
    }
    
    // Create a copy for sorting
    AddressBook tempBook = *addressBook;
    sortContacts(&tempBook, choice);
    
    printf("\nContact List:\n");
    printf("=============\n");
    printf("%-5s %-20s %-15s %-30s\n", "ID", "Name", "Phone", "Email");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < tempBook.contactCount; i++) {
        printf("%-5d %-20s %-15s %-30s\n", 
               tempBook.contacts[i].id,
               tempBook.contacts[i].name,
               tempBook.contacts[i].phone,
               tempBook.contacts[i].email);
    }
    
    printf("--------------------------------------------------------------------\n");
    printf("Total contacts: %d\n", tempBook.contactCount);
    
    return SUCCESS;
}