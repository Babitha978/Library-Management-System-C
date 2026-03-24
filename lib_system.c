#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    char author[50];
    int isIssued;
};

void addBook() {
    FILE *fp = fopen("library.txt", "ab");
    struct Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", b.name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    b.isIssued = 0;

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book Added Successfully!\n");
}

void displayBooks() {
    FILE *fp = fopen("library.txt", "rb");
    struct Book b;

    while (fread(&b, sizeof(b), 1, fp)) {
        printf("\nID: %d\nName: %s\nAuthor: %s\nStatus: %s\n",
               b.id, b.name, b.author,
               b.isIssued ? "Issued" : "Available");
    }

    fclose(fp);
}

void searchBook() {
    FILE *fp = fopen("library.txt", "rb");
    struct Book b;
    int id, found = 0;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("Name: %s\nAuthor: %s\nStatus: %s\n",
                   b.name, b.author,
                   b.isIssued ? "Issued" : "Available");
            found = 1;
            break;
        }
    }

    if (!found) printf("Book not found!\n");

    fclose(fp);
}

void issueBook() {
    FILE *fp = fopen("library.txt", "rb+");
    struct Book b;
    int id;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            if (b.isIssued) {
                printf("Already Issued!\n");
            } else {
                b.isIssued = 1;
                fseek(fp, -sizeof(b), SEEK_CUR);
                fwrite(&b, sizeof(b), 1, fp);
                printf("Book Issued Successfully!\n");
            }
            fclose(fp);
            return;
        }
    }

    printf("Book not found!\n");
    fclose(fp);
}

void returnBook() {
    FILE *fp = fopen("library.txt", "rb+");
    struct Book b;
    int id;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            if (!b.isIssued) {
                printf("Book was not issued!\n");
            } else {
                b.isIssued = 0;
                fseek(fp, -sizeof(b), SEEK_CUR);
                fwrite(&b, sizeof(b), 1, fp);
                printf("Book Returned Successfully!\n");
            }
            fclose(fp);
            return;
        }
    }

    printf("Book not found!\n");
    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n2. Display Books\n3. Search Book\n");
        printf("4. Issue Book\n5. Return Book\n6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
