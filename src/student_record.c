#include <stdio.h>
#include <stdlib.h>

struct student {
    int roll;
    char name[50];
    char branch[30];
    float marks;
};

/* Function declarations */
void addRecord();
void displayRecords();
void searchRecord();
void updateRecord();
void deleteRecord();

int main() {
    int choice;

    do {
        printf("\n----- Student Record Management System -----\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by Roll No\n");
        printf("4. Update Record\n");
        printf("5. Delete Record\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: searchRecord(); break;
            case 4: updateRecord(); break;
            case 5: deleteRecord(); break;
            case 6: printf("\nExiting program...\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

/* Add student record */
void addRecord() {
    FILE *fp;
    struct student s;

    fp = fopen("student.dat", "ab");

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Branch: ");
    scanf(" %[^\n]", s.branch);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("\nRecord added successfully!\n");
}

/* Display all records */
void displayRecords() {
    FILE *fp;
    struct student s;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll No : %d", s.roll);
        printf("\nName    : %s", s.name);
        printf("\nBranch  : %s", s.branch);
        printf("\nMarks  : %.2f\n", s.marks);
    }

    fclose(fp);
}

/* Search a record */
void searchRecord() {
    FILE *fp;
    struct student s;
    int roll, found = 0;

    fp = fopen("student.dat", "rb");

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("\nRecord Found!");
            printf("\nName   : %s", s.name);
            printf("\nBranch : %s", s.branch);
            printf("\nMarks : %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nRecord not found!\n");

    fclose(fp);
}

/* Update a record */
void updateRecord() {
    FILE *fp;
    struct student s;
    int roll, found = 0;

    fp = fopen("student.dat", "rb+");

    printf("\nEnter Roll Number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll) {
            printf("\nEnter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Branch: ");
            scanf(" %[^\n]", s.branch);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    if (found)
        printf("\nRecord updated successfully!\n");
    else
        printf("\nRecord not found!\n");

    fclose(fp);
}

/* Delete a record */
void deleteRecord() {
    FILE *fp, *temp;
    struct student s;
    int roll, found = 0;

    fp = fopen("student.dat", "rb");
    temp = fopen("temp.dat", "wb");

    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.roll == roll)
            found = 1;
        else
            fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found)
        printf("\nRecord deleted successfully!\n");
    else
        printf("\nRecord not found!\n");
}