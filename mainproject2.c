#include <stdio.h>
#include <string.h>

/* ---------- STRUCTURES ---------- */

struct User {
    char username[20];
    char password[20];
};

struct Pet {
    int id;
    char name[20];
    char type[10];     // Cat, Dog, Bird, Fish
    char breed[20];
    int age;
    char status[15];   // Available / Adopted
};

/* ---------- FUNCTION DECLARATION ---------- */

void signup();
int login(char role[]);

/* Admin functions */
void adminMenu();
void addPet();
void viewPet();
void editPet();
void deletePet();

/* User functions */
void userMenu();
void adoptPet();

/* ---------- MAIN FUNCTION ---------- */

int main() {
    int choice;
    char role[10];

    while (1) {
        printf("\n=== PET ADOPTION MANAGEMENT SYSTEM ===\n");
        printf("1. Sign Up (User)\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            signup();
        }
        else if (choice == 2) {
            if (login(role)) {
                if (strcmp(role, "admin") == 0)
                    adminMenu();
                else
                    userMenu();
            }
        }
        else if (choice == 3) {
            printf("Thank you!\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

/* ---------- SIGNUP (USER ONLY) ---------- */

void signup() {
    FILE *fp;
    struct User u;

    fp = fopen("users.txt", "a");

    printf("\n--- User Signup ---\n");
    printf("Username: ");
    scanf("%s", u.username);
    printf("Password: ");
    scanf("%s", u.password);

    fprintf(fp, "%s %s\n", u.username, u.password);
    fclose(fp);

    printf("Signup successful!\n");
}

/* ---------- LOGIN ---------- */

int login(char role[]) {
    FILE *fp;
    struct User u;
    char uname[20], pass[20];

    printf("\n--- Login ---\n");
    printf("Username: ");
    scanf("%s", uname);
    printf("Password: ");
    scanf("%s", pass);

    /* Admin check */
    if (strcmp(uname, "admin") == 0 && strcmp(pass, "admin123") == 0) {
        strcpy(role, "admin");
        printf("Admin login successful!\n");
        return 1;
    }

    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("No users found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s", u.username, u.password) != EOF) {
        if (strcmp(uname, u.username) == 0 &&
            strcmp(pass, u.password) == 0) {
            strcpy(role, "user");
            fclose(fp);
            printf("User login successful!\n");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid login!\n");
    return 0;
}

/* ---------- ADMIN MENU ---------- */

void adminMenu() {
    int choice;
    while (1) {
        printf("\n=== ADMIN MENU ===\n");
        printf("1. Add Pet\n");
        printf("2. View Pets\n");
        printf("3. Edit Pet\n");
        printf("4. Delete Pet\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) addPet();
        else if (choice == 2) viewPet();
        else if (choice == 3) editPet();
        else if (choice == 4) deletePet();
        else if (choice == 5) break;
        else printf("Invalid choice!\n");
    }
}

/* ---------- USER MENU ---------- */

void userMenu() {
    int choice;
    while (1) {
        printf("\n=== USER MENU ===\n");
        printf("1. View Pets\n");
        printf("2. Adopt Pet\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) viewPet();
        else if (choice == 2) adoptPet();
        else if (choice == 3) break;
        else printf("Invalid choice!\n");
    }
}

/* ---------- ADD PET (ADMIN) ---------- */

void addPet() {
    FILE *fp;
    struct Pet p;

    fp = fopen("pets.txt", "a");

    printf("\n--- Add Pet ---\n");
    printf("Pet ID: ");
    scanf("%d", &p.id);
    printf("Name: ");
    scanf("%s", p.name);
    printf("Type (Cat/Dog/Bird/Fish): ");
    scanf("%s", p.type);
    printf("Breed: ");
    scanf("%s", p.breed);
    printf("Age: ");
    scanf("%d", &p.age);
    strcpy(p.status, "Available");

    fprintf(fp, "%d %s %s %s %d %s\n",
            p.id, p.name, p.type, p.breed, p.age, p.status);

    fclose(fp);
    printf("Pet added successfully!\n");
}

/* ---------- VIEW PET ---------- */

/*void viewPet() {
    FILE *fp;
    struct Pet p;

    fp = fopen("pets.txt", "r");
    if (fp == NULL) {
        printf("No pets found!\n");
        return;
    }

    printf("\n--- Pet List ---\n");
    while (fscanf(fp, "%d %s %s %s %d %s",
           &p.id, p.name, p.type, p.breed, &p.age, p.status) != EOF) {

        printf("ID:%d Name:%s Type:%s Breed:%s Age:%d Status:%s\n",
               p.id, p.name, p.type, p.breed, p.age, p.status);
    }
    fclose(fp);
} */







void viewPet() {
    FILE *fp;
    struct Pet p;
    int count = 0;

    fp = fopen("pets.txt", "r");
    if (fp == NULL) {
        printf("\nNo pet records found. Add some pets first!\n");
        return;
    }

    printf("\n--- Current Pet Records ---\n");
    printf("ID\tName\tType\tBreed\t\tAge\tStatus\n");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %s %s %s %d %s", &p.id, p.name, p.type, p.breed, &p.age, p.status) != EOF) {
        printf("%d\t%s\t%s\t%s\t%d\t%s\n", p.id, p.name, p.type, p.breed, p.age, p.status);
        count++;
    }

    if (count == 0) {
        printf("The file is empty.\n");
    }
    printf("------------------------------------------------------------\n");
    fclose(fp);
}







/* ---------- EDIT PET (ADMIN) ---------- */

void editPet() {
    FILE *fp, *temp;
    struct Pet p;
    int id, found = 0;

    fp = fopen("pets.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter pet ID to edit: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %s %d %s",
           &p.id, p.name, p.type, p.breed, &p.age, p.status) != EOF) {

        if (p.id == id) {
            printf("New Name: ");
            scanf("%s", p.name);
            printf("New Type: ");
            scanf("%s", p.type);
            printf("New Breed: ");
            scanf("%s", p.breed);
            printf("New Age: ");
            scanf("%d", &p.age);
            found = 1;
        }
        fprintf(temp, "%d %s %s %s %d %s\n",
                p.id, p.name, p.type, p.breed, p.age, p.status);
    }

    fclose(fp);
    fclose(temp);

    remove("pets.txt");
    rename("temp.txt", "pets.txt");

    if (found) printf("Pet updated!\n");
    else printf("Pet not found!\n");
}

/* ---------- DELETE PET (ADMIN) ---------- */

void deletePet() {
    FILE *fp, *temp;
    struct Pet p;
    int id, found = 0;

    fp = fopen("pets.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter pet ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %s %d %s",
           &p.id, p.name, p.type, p.breed, &p.age, p.status) != EOF) {

        if (p.id == id)
            found = 1;
        else
            fprintf(temp, "%d %s %s %s %d %s\n",
                    p.id, p.name, p.type, p.breed, p.age, p.status);
    }

    fclose(fp);
    fclose(temp);

    remove("pets.txt");
    rename("temp.txt", "pets.txt");

    if (found) printf("Pet deleted!\n");
    else printf("Pet not found!\n");
}

/* ---------- ADOPT PET (USER) ---------- */

void adoptPet() {
    FILE *fp, *temp;
    struct Pet p;
    int id, found = 0;

    fp = fopen("pets.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter pet ID to adopt: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %s %s %s %d %s",
           &p.id, p.name, p.type, p.breed, &p.age, p.status) != EOF) {

        if (p.id == id && strcmp(p.status, "Available") == 0) {
            strcpy(p.status, "Adopted");
            found = 1;
            printf("Pet adopted successfully!\n");
        }
        fprintf(temp, "%d %s %s %s %d %s\n",
                p.id, p.name, p.type, p.breed, p.age, p.status);
    }

    fclose(fp);
    fclose(temp);

    remove("pets.txt");
    rename("temp.txt", "pets.txt");

    if (!found)
        printf("Pet not available or not found!\n");
}

