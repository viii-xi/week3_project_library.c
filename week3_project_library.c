#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

// Structure to hold book info
typedef struct {
    int id;
    char title[50];
    char author[50];
    int quantity;
} Book;

// Function prototypes
void addBook(Book library[], int *count);
void displayBooks(Book library[], int count);
void searchBookByID(Book library[], int count);
void updateQuantity(Book library[], int count);
void saveToFile(Book library[], int count);
void loadFromFile(Book library[], int *count);

int main() {
    Book library[MAX_BOOKS];
    int count = 0;
    int choice;

    // Load previous data if available
    loadFromFile(library, &count);

    do {
        printf("\n---- Library Management System ----\n");
        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Update Quantity\n");
        printf("5. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(library, &count);
                break;
            case 2:
                displayBooks(library, count);
                break;
            case 3:
                searchBookByID(library, count);
                break;
            case 4:
                updateQuantity(library, count);
                break;
            case 5:
                saveToFile(library, count);
                printf("Data saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add new book
void addBook(Book library[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book b;
    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    printf("Enter Title: ");
    scanf(" %[^\n]", b.title);
    printf("Enter Author: ");
    scanf(" %[^\n]", b.author);
    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    library[*count] = b;
    (*count)++;
    printf("Book added successfully!\n");
}

// Function to display all books
void displayBooks(Book library[], int count) {
    if (count == 0) {
        printf("No books available.\n");
        return;
    }

    printf("\n%-5s %-20s %-20s %-10s\n", "ID", "Title", "Author", "Quantity");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-20s %-10d\n",
               library[i].id, library[i].title,
               library[i].author, library[i].quantity);
    }
}

// Function to search book by ID
void searchBookByID(Book library[], int count) {
    int id;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (library[i].id == id) {
            printf("Book Found!\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nQuantity: %d\n",
                   library[i].id, library[i].title,
                   library[i].author, library[i].quantity);
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

// Function to update quantity
void updateQuantity(Book library[], int count) {
    int id, newQty;
    printf("Enter Book ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (library[i].id == id) {
            printf("Enter new quantity: ");
            scanf("%d", &newQty);
            library[i].quantity = newQty;
            printf("Quantity updated successfully!\n");
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

// Function to save data to file
void saveToFile(Book library[], int count) {
    FILE *fp = fopen("library_data.txt", "w");
    if (fp == NULL) {
        printf("Error saving file.\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(library, sizeof(Book), count, fp);
    fclose(fp);
}

// Function to load data from file
void loadFromFile(Book library[], int *count) {
    FILE *fp = fopen("library_data.txt", "r");
    if (fp == NULL) {
        return; // No previous file, start fresh
    }
    fread(count, sizeof(int), 1, fp);
    fread(library, sizeof(Book), *count, fp);
    fclose(fp);
}
