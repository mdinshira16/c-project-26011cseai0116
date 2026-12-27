#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 20
#define TITLE_LEN 50
#define TYPE_LEN 15

typedef struct {
    char title[TITLE_LEN];
    char type[TYPE_LEN];
    int totalPages;
    int pagesRead;
} ReadingItem;

void removeNewline(char text[]) {
    text[strcspn(text, "\n")] = '\0';
}

void readText(const char *prompt, char text[], int size) {
    printf("%s", prompt);

    if (fgets(text, size, stdin) != NULL) {
        removeNewline(text);
    } else {
        text[0] = '\0';
    }
}

int readInteger(const char *prompt) {
    char input[100];
    char *end;
    long value;

    while (1) {
        readText(prompt, input, sizeof(input));
        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (input[0] != '\0' && *end == '\0') {
            return (int)value;
        }

        printf("Invalid input. Please enter a whole number.\n");
    }
}

int findItem(ReadingItem items[], int count, const char title[]) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].title, title) == 0) {
            return i;
        }
    }

    return -1;
}

void addItem(ReadingItem items[], int *count) {
    char title[TITLE_LEN];
    char typeChoice[20];
    int totalPages;

    if (*count >= MAX_ITEMS) {
        printf("\nThe reading list is full. You cannot add more items.\n");
        return;
    }

    readText("\nEnter book/article title: ", title, sizeof(title));

    if (title[0] == '\0') {
        printf("Title cannot be empty.\n");
        return;
    }

    if (findItem(items, *count, title) != -1) {
        printf("An item with this title already exists.\n");
        return;
    }

    readText("Enter type (Book or Article): ", typeChoice, sizeof(typeChoice));

    if (strcmp(typeChoice, "Book") == 0 ||
        strcmp(typeChoice, "book") == 0) {
        strcpy(items[*count].type, "Book");
    } else if (strcmp(typeChoice, "Article") == 0 ||
               strcmp(typeChoice, "article") == 0) {
        strcpy(items[*count].type, "Article");
    } else {
        printf("Invalid type. Enter Book or Article.\n");
        return;
    }

    totalPages = readInteger("Enter total number of pages: ");

    if (totalPages <= 0) {
        printf("Total pages must be greater than 0. Item was not added.\n");
        return;
    }

    strcpy(items[*count].title, title);
    items[*count].totalPages = totalPages;
    items[*count].pagesRead = 0;

    (*count)++;
    printf("Reading item added successfully.\n");
}

void updateProgress(ReadingItem items[], int count) {
    char title[TITLE_LEN];
    int index;
    int newPagesRead;

    if (count == 0) {
        printf("\nNo reading items are available. Add an item first.\n");
        return;
    }

    readText("\nEnter the title to update: ", title, sizeof(title));
    index = findItem(items, count, title);

    if (index == -1) {
        printf("Reading item not found. Check the title and try again.\n");
        return;
    }

    printf("Current progress: %d of %d pages.\n",
           items[index].pagesRead, items[index].totalPages);

    newPagesRead = readInteger("Enter the total pages read so far: ");

    if (newPagesRead < 0) {
        printf("Pages read cannot be below 0.\n");
    } else if (newPagesRead > items[index].totalPages) {
        printf("Pages read cannot exceed the total pages (%d).\n",
               items[index].totalPages);
    } else {
        items[index].pagesRead = newPagesRead;
        printf("Reading progress updated successfully.\n");
    }
}

void displayAllItems(ReadingItem items[], int count) {
    int i;
    float percentage;

    if (count == 0) {
        printf("\nNo reading items have been added yet.\n");
        return;
    }

    printf("\n---------------- READING LIST ----------------\n");

    for (i = 0; i < count; i++) {
        percentage = (float)items[i].pagesRead /
                     items[i].totalPages * 100.0f;

        printf("\nTitle       : %s\n", items[i].title);
        printf("Type        : %s\n", items[i].type);
        printf("Pages read  : %d/%d\n",
               items[i].pagesRead, items[i].totalPages);
        printf("Completion  : %.2f%%\n", percentage);

        if (items[i].pagesRead == items[i].totalPages) {
            printf("Status      : Completed\n");
        } else {
            printf("Status      : In progress\n");
        }
    }

    printf("\n-----------------------------------------------\n");
}

void showCompletedItems(ReadingItem items[], int count) {
    int i;
    int found = 0;

    printf("\n------------- COMPLETED ITEMS -------------\n");

    for (i = 0; i < count; i++) {
        if (items[i].pagesRead == items[i].totalPages) {
            printf("%s (%s) - %d pages\n",
                   items[i].title, items[i].type, items[i].totalPages);
            found = 1;
        }
    }

    if (!found) {
        printf("No completed books or articles yet.\n");
    }

    printf("--------------------------------------------\n");
}

void showTotalPagesRead(ReadingItem items[], int count) {
    int i;
    int total = 0;

    for (i = 0; i < count; i++) {
        total += items[i].pagesRead;
    }

    printf("\nTotal pages read across all items: %d\n", total);
}

int main(void) {
    ReadingItem items[MAX_ITEMS];
    int count = 0;
    int choice;

    do {
        printf("\n========== READING PROGRESS TRACKER ==========\n");
        printf("1. Add a book or article\n");
        printf("2. Update reading progress\n");
        printf("3. Display all reading items\n");
        printf("4. Show completed items\n");
        printf("5. Show total pages read\n");
        printf("6. Exit\n");
        printf("==============================================\n");

        choice = readInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                addItem(items, &count);
                break;
            case 2:
                updateProgress(items, count);
                break;
            case 3:
                displayAllItems(items, count);
                break;
            case 4:
                showCompletedItems(items, count);
                break;
            case 5:
                showTotalPagesRead(items, count);
                break;
            case 6:
                printf("\nThank you for using Reading Progress Tracker.\n");
                break;
            default:
                printf("\nInvalid choice. Please select a number from 1 to 6.\n");
        }

    } while (choice != 6);

    return 0;
}
