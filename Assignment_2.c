#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "users.txt"

typedef struct
{
    int id;
    char name[50];
    int age;
} User;

void createUser();
void readUsers();
void updateUser();
void deleteUser();

void initializeFile()
{
    FILE *file = fopen(FILENAME, "a");
    if (!file)
    {
        printf("Error creating file.\n");
        exit(1);
    }
    fclose(file);
}

void createUser()
{
    User u;
    printf("Enter ID: ");
    scanf("%d", &u.id);
    printf("Enter Name: ");
    scanf("%s", u.name);
    printf("Enter Age: ");
    scanf("%d", &u.age);

    FILE *file = fopen(FILENAME, "a");
    if (!file)
    {
        printf("Error opening file.\n");
        return;
    }
    fprintf(file, "%d %s %d\n", u.id, u.name, u.age);
    fclose(file);
    printf("User added successfully!\n");
}

void readUsers()
{
    FILE *file = fopen(FILENAME, "r");
    if (!file)
    {
        printf("Error opening file.\n");
        return;
    }

    User u;
    printf("\n--- User Records ---\n");
    while (fscanf(file, "%d %s %d", &u.id, u.name, &u.age) == 3)
    {
        printf("ID: %d | Name: %s | Age: %d\n", u.id, u.name, u.age);
    }
    fclose(file);
}

void updateUser()
{
    int targetId;
    printf("Enter ID to update: ");
    scanf("%d", &targetId);

    FILE *file = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp)
    {
        printf("Error opening file.\n");
        return;
    }

    User u;
    int found = 0;
    while (fscanf(file, "%d %s %d", &u.id, u.name, &u.age) == 3)
    {
        if (u.id == targetId)
        {
            found = 1;
            printf("Enter new Name: ");
            scanf("%s", u.name);
            printf("Enter new Age: ");
            scanf("%d", &u.age);
        }
        fprintf(temp, "%d %s %d\n", u.id, u.name, u.age);
    }

    fclose(file);
    fclose(temp);
    remove(FILENAME);
    rename("temp.txt", FILENAME);

    if (found)
        printf("User updated successfully!\n");
    else
        printf("User with ID %d not found.\n", targetId);
}

void deleteUser()
{
    int targetId;
    printf("Enter ID to delete: ");
    scanf("%d", &targetId);

    FILE *file = fopen(FILENAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp)
    {
        printf("Error opening file.\n");
        return;
    }

    User u;
    int found = 0;
    while (fscanf(file, "%d %s %d", &u.id, u.name, &u.age) == 3)
    {
        if (u.id == targetId)
        {
            found = 1;
            continue; 
        }
        fprintf(temp, "%d %s %d\n", u.id, u.name, u.age);
    }

    fclose(file);
    fclose(temp);
    remove(FILENAME);
    rename("temp.txt", FILENAME);

    if (found)
        printf("User deleted successfully!\n");
    else
        printf("User with ID %d not found.\n", targetId);
}

int main()
{
    initializeFile();

    int choice;
    while (1)
    {
        printf("\n--- User Management ---\n");
        printf("1. Create User\n");
        printf("2. Read Users\n");
        printf("3. Update User\n");
        printf("4. Delete User\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createUser();
            break;
        case 2:
            readUsers();
            break;
        case 3:
            updateUser();
            break;
        case 4:
            deleteUser();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
