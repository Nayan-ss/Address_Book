#include <stdio.h>
#include <stdlib.h>
#include "contact.h"

void displayMenu(void) {
    printf("\n========================================\n");
    printf("           ADDRESS BOOK MANAGER\n");
    printf("========================================\n");
    printf("1. Create contact\n");
    printf("2. Search contact\n");
    printf("3. Edit contact\n");
    printf("4. Delete contact\n");
    printf("5. List all contacts\n");
    printf("6. Save contacts & Exit\n");
    printf("7. Exit without saving\n");
    printf("========================================\n");
}

int getMenuChoice(void) {
    int choice;
    printf("Enter your choice (1-7): ");
    
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return -1;
    }
    clearInputBuffer();
    
    return choice;
}

int main() {
    AddressBook addressBook;
    int choice;
    int result;
    
    printf("Initializing Address Book...\n");
    
    // Initialize the address book
    result = initialize(&addressBook);
    if (result != SUCCESS) {
        printf("Error initializing address book. Error code: %d\n", result);
        return 1;
    }
    
    printf("Address Book initialized successfully!\n");
    printf("Total contacts loaded: %d\n", addressBook.contactCount);
    
    do {
        displayMenu();
        choice = getMenuChoice();
        
        if (choice == -1) {
            printf("Invalid input. Please enter a number between 1-7.\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                result = createContact(&addressBook);
                if (result != SUCCESS) {
                    printf("Error creating contact. Error code: %d\n", result);
                }
                break;
                
            case 2:
                result = searchContact(&addressBook);
                if (result != SUCCESS) {
                    printf("Error searching contacts. Error code: %d\n", result);
                }
                break;
                
            case 3:
                result = editContact(&addressBook);
                if (result != SUCCESS) {
                    if (result == ERROR_NOT_FOUND) {
                        printf("Contact not found.\n");
                    } else {
                        printf("Error editing contact. Error code: %d\n", result);
                    }
                }
                break;
                
            case 4:
                result = deleteContact(&addressBook);
                if (result != SUCCESS) {
                    if (result == ERROR_NOT_FOUND) {
                        printf("Contact not found.\n");
                    } else {
                        printf("Error deleting contact. Error code: %d\n", result);
                    }
                }
                break;
                
            case 5:
                result = listContacts(&addressBook);
                if (result != SUCCESS) {
                    printf("Error listing contacts. Error code: %d\n", result);
                }
                break;
                
            case 6:
                printf("Saving contacts...\n");
                result = saveContactsToFile(&addressBook);
                if (result == SUCCESS) {
                    printf("Contacts saved successfully!\n");
                    printf("Thank you for using Address Book Manager!\n");
                } else {
                    printf("Error saving contacts. Error code: %d\n", result);
                    printf("Data may not be saved. Do you still want to exit? (y/N): ");
                    char confirm;
                    if (scanf(" %c", &confirm) == 1 && (confirm == 'y' || confirm == 'Y')) {
                        printf("Exiting without saving...\n");
                    } else {
                        clearInputBuffer();
                        choice = 0; // Continue the loop
                    }
                }
                break;
                
            case 7:
                printf("Exiting without saving...\n");
                printf("Thank you for using Address Book Manager!\n");
                break;
                
            default:
                printf("Invalid choice. Please enter a number between 1-7.\n");
                break;
        }
        
        if (choice >= 1 && choice <= 5) {
            printf("\nPress Enter to continue...");
            getchar();
        }
        
    } while (choice != 6 && choice != 7);
    
    return 0;
}