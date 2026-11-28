#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    int available;
    char student[20];
};

int findBook(struct Book *lib, int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (lib[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addBook(struct Book *lib, int *count) {
    struct Book *b = &lib[*count];
    printf("Enter book ID: ");
    scanf("%d", &b->id);
    if (findBook(lib, *count, b->id) != -1) {
        printf("This ID already exists.\n");
        return;
    }
    printf("Enter title: ");
    scanf(" %[^\n]", b->title);
    printf("Enter author: ");
    scanf(" %[^\n]", b->author);
    b->available = 1;
    strcpy(b->student, "none");
    (*count)++;
    printf("Book added.\n");
}

void showBooks(struct Book *lib, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("\nID: %d\n", lib[i].id);
        printf("Title: %s\n", lib[i].title);
        printf("Author: %s\n", lib[i].author);
        if (lib[i].available == 1) {
            printf("Status: Available\n");
        } else {
            printf("Status: Issued to %s\n", lib[i].student);
        }
    }
    if (count == 0) {
        printf("No books yet.\n");
    }
}

void searchBook(struct Book *lib, int count) {
    int id, pos;
    printf("Enter book ID: ");
    scanf("%d", &id);
    pos = findBook(lib, count, id);
    if (pos == -1) {
        printf("Book not found.\n");
    } else if (lib[pos].available == 1) {
        printf("%s by %s is available.\n", lib[pos].title, lib[pos].author);
    } else {
        printf("%s is issued to %s.\n", lib[pos].title, lib[pos].student);
    }
}

void issueBook(struct Book *lib, int count) {
    int id, pos;
    printf("Enter book ID: ");
    scanf("%d", &id);
    pos = findBook(lib, count, id);
    if (pos == -1) {
        printf("Book not found.\n");
    } else if (lib[pos].available == 0) {
        printf("Already issued to %s.\n", lib[pos].student);
    } else {
        printf("Enter student UID: ");
        scanf("%s", lib[pos].student);
        lib[pos].available = 0;
        printf("Book issued.\n");
    }
}

void returnBook(struct Book *lib, int count) {
    int id, pos;
    printf("Enter book ID: ");
    scanf("%d", &id);
    pos = findBook(lib, count, id);
    if (pos == -1) {
        printf("Book not found.\n");
    } else if (lib[pos].available == 1) {
        printf("This book was not issued.\n");
    } else {
        lib[pos].available = 1;
        strcpy(lib[pos].student, "none");
        printf("Book returned.\n");
    }
}

void report(struct Book *lib, int count) {
    int i, available = 0;
    for (i = 0; i < count; i++) {
        if (lib[i].available == 1) {
            available++;
        }
    }
    printf("Total books: %d\n", count);
    printf("Available: %d\n", available);
    printf("Issued: %d\n", count - available);
}

int main() {
    struct Book lib[100];
    int count = 0;
    int choice;

    do {
        printf("\n--- Library Menu ---\n");
        printf("1. Add book\n");
        printf("2. Show all books\n");
        printf("3. Search book\n");
        printf("4. Issue book\n");
        printf("5. Return book\n");
        printf("6. Availability report\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addBook(lib, &count);
        } else if (choice == 2) {
            showBooks(lib, count);
        } else if (choice == 3) {
            searchBook(lib, count);
        } else if (choice == 4) {
            issueBook(lib, count);
        } else if (choice == 5) {
            returnBook(lib, count);
        } else if (choice == 6) {
            report(lib, count);
        } else if (choice != 7) {
            printf("Wrong choice.\n");
        }
    } while (choice != 7);

    return 0;
}