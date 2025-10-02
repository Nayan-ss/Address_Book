#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "file.h"

#define CONTACTS_FILE "contacts.txt"
#define BACKUP_FILE "contacts_backup.txt"

int saveContactsToFile(AddressBook *addressBook) {
    if (addressBook == NULL) {
        printf("Error: Invalid address book pointer.\n");
        return ERROR_INVALID_INPUT;
    }
    
    // Create backup before saving
    createBackupFile(CONTACTS_FILE);
    
    FILE *file = fopen(CONTACTS_FILE, "w");
    if (file == NULL) {
        printf("Error: Cannot open file for writing.\n");
        return ERROR_FILE_IO;
    }
    
    // Write header
    fprintf(file, "# Address Book Data File\n");
    fprintf(file, "# Format: ID|Name|Phone|Email\n");
    fprintf(file, "# Generated on: %s", ctime(&(time_t){time(NULL)}));
    fprintf(file, "COUNT=%d\n", addressBook->contactCount);
    fprintf(file, "NEXT_ID=%d\n", addressBook->nextId);
    fprintf(file, "---\n");
    
    // Write contacts
    for (int i = 0; i < addressBook->contactCount; i++) {
        Contact *contact = &addressBook->contacts[i];
        fprintf(file, "%d|%s|%s|%s\n", 
                contact->id, 
                contact->name, 
                contact->phone, 
                contact->email);
    }
    
    fclose(file);
    printf("Contacts saved successfully to %s\n", CONTACTS_FILE);
    return SUCCESS;
}

int loadContactsFromFile(AddressBook *addressBook) {
    if (addressBook == NULL) {
        printf("Error: Invalid address book pointer.\n");
        return ERROR_INVALID_INPUT;
    }
    
    FILE *file = fopen(CONTACTS_FILE, "r");
    if (file == NULL) {
        printf("No existing contacts file found. Starting with empty address book.\n");
        return SUCCESS; // Not an error if file doesn't exist
    }
    
    char line[256];
    int lineNumber = 0;
    int contactsLoaded = 0;
    int expectedCount = 0;
    int nextId = 1;
    
    // Read header information
    while (fgets(line, sizeof(line), file) != NULL) {
        lineNumber++;
        
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }
        
        // Check for separator
        if (strcmp(line, "---\n") == 0) {
            break;
        }
        
        // Parse header fields
        if (strncmp(line, "COUNT=", 6) == 0) {
            expectedCount = atoi(line + 6);
        } else if (strncmp(line, "NEXT_ID=", 8) == 0) {
            nextId = atoi(line + 8);
        }
    }
    
    // Read contacts
    while (fgets(line, sizeof(line), file) != NULL && contactsLoaded < MAX_CONTACTS) {
        lineNumber++;
        
        // Remove newline
        line[strcspn(line, "\n")] = '\0';
        
        // Skip empty lines
        if (strlen(line) == 0) {
            continue;
        }
        
        // Parse contact data (ID|Name|Phone|Email)
        char *token;
        char *saveptr;
        Contact contact;
        
        // Parse ID
        token = strtok_r(line, "|", &saveptr);
        if (token == NULL) {
            printf("Warning: Invalid contact format at line %d, skipping.\n", lineNumber);
            continue;
        }
        contact.id = atoi(token);
        
        // Parse Name
        token = strtok_r(NULL, "|", &saveptr);
        if (token == NULL) {
            printf("Warning: Invalid contact format at line %d, skipping.\n", lineNumber);
            continue;
        }
        strncpy(contact.name, token, MAX_NAME_LEN);
        contact.name[MAX_NAME_LEN] = '\0';
        
        // Parse Phone
        token = strtok_r(NULL, "|", &saveptr);
        if (token == NULL) {
            printf("Warning: Invalid contact format at line %d, skipping.\n", lineNumber);
            continue;
        }
        strncpy(contact.phone, token, MAX_PHONE_LEN);
        contact.phone[MAX_PHONE_LEN] = '\0';
        
        // Parse Email
        token = strtok_r(NULL, "|", &saveptr);
        if (token == NULL) {
            printf("Warning: Invalid contact format at line %d, skipping.\n", lineNumber);
            continue;
        }
        strncpy(contact.email, token, MAX_EMAIL_LEN);
        contact.email[MAX_EMAIL_LEN] = '\0';
        
        // Validate contact data
        if (validateName(contact.name) != SUCCESS ||
            validatePhone(contact.phone) != SUCCESS ||
            validateEmail(contact.email) != SUCCESS) {
            printf("Warning: Invalid contact data at line %d, skipping.\n", lineNumber);
            continue;
        }
        
        // Add contact
        addressBook->contacts[addressBook->contactCount] = contact;
        addressBook->contactCount++;
        contactsLoaded++;
    }
    
    // Set next ID
    addressBook->nextId = nextId;
    
    fclose(file);
    
    if (contactsLoaded != expectedCount) {
        printf("Warning: Expected %d contacts but loaded %d.\n", expectedCount, contactsLoaded);
    }
    
    printf("Loaded %d contacts from %s\n", contactsLoaded, CONTACTS_FILE);
    return SUCCESS;
}

int createBackupFile(const char *filename) {
    if (filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *source = fopen(filename, "r");
    if (source == NULL) {
        // File doesn't exist, no backup needed
        return SUCCESS;
    }
    
    FILE *backup = fopen(BACKUP_FILE, "w");
    if (backup == NULL) {
        fclose(source);
        printf("Warning: Cannot create backup file.\n");
        return ERROR_FILE_IO;
    }
    
    // Copy file contents
    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytesRead, backup);
    }
    
    fclose(source);
    fclose(backup);
    
    printf("Backup created: %s\n", BACKUP_FILE);
    return SUCCESS;
}

int restoreFromBackup(const char *filename, AddressBook *addressBook) {
    if (filename == NULL || addressBook == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *backup = fopen(BACKUP_FILE, "r");
    if (backup == NULL) {
        printf("No backup file found.\n");
        return ERROR_FILE_IO;
    }
    
    FILE *target = fopen(filename, "w");
    if (target == NULL) {
        fclose(backup);
        printf("Error: Cannot create target file.\n");
        return ERROR_FILE_IO;
    }
    
    // Copy backup to target file
    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), backup)) > 0) {
        fwrite(buffer, 1, bytesRead, target);
    }
    
    fclose(backup);
    fclose(target);
    
    // Reload the restored data
    int result = loadContactsFromFile(addressBook);
    if (result == SUCCESS) {
        printf("Successfully restored from backup.\n");
    }
    
    return result;
}