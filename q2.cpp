#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define maxlevelnum 50
#define maxlen 150
#define maxwords 7

int countWords(char *str) {
    int count = 0;
    char temp[maxlen];
    strcpy(temp, str);

    char *token = strtok(temp, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void loadLevels(char arr[maxlevelnum][maxlen], int *count) {
    FILE *f = fopen("levels.txt", "r");
    if (!f) return;

    while (fgets(arr[*count], maxlen, f)) {
        arr[*count][strcspn(arr[*count], "\n")] = 0;
        (*count)++;
    }
    fclose(f);
}

void saveLevels(char arr[maxlevelnum][maxlen], int count) {
    FILE *f = fopen("levels.txt", "w");

    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", arr[i]);

    fclose(f);
}

void addLevel(char arr[maxlevelnum][maxlen], int *count) {
    char temp[maxlen];

    if (*count >= maxlevelnum) {
        printf("List full.\n");
        return;
    }

    printf("Enter new level description: ");
    fgets(temp, maxlen, stdin);
    temp[strcspn(temp, "\n")] = 0;

    if (countWords(temp) > maxwords) {
        printf("Error: Level description cannot exceed %d words.\n", maxwords);
        return;
    }

    strcpy(arr[*count], temp);
    (*count)++;
}

void deleteLevel(char arr[maxlevelnum][maxlen], int *count) {
    char name[maxlen];
    printf("Enter level to delete: ");
    fgets(name,maxlen, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcmp(arr[i], name) == 0) {
            for (int j = i; j < *count - 1; j++)
                strcpy(arr[j], arr[j + 1]);

            (*count)--;
            printf("Deleted.\n");
            return;
        }
    }
    printf("Not found.\n");
}

void updateLevel(char arr[maxlevelnum][maxlen], int count) {
    char old[maxlen];
    char newdesc[maxlen];

    printf("Enter level to update: ");
    fgets(old, maxlen, stdin);
    old[strcspn(old, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(arr[i], old) == 0) {

            printf("Enter new description: ");
            fgets(newdesc, maxlen, stdin);
            newdesc[strcspn(newdesc, "\n")] = 0;

            if (countWords(newdesc) > maxwords) {
                printf("Error: Level description cannot exceed 7 words.\n");
                return;
            }

            strcpy(arr[i], newdesc);
            printf("Updated.\n");
            return;
        }
    }
    printf("Not found.\n");
}

void searchLevel(char arr[maxlevelnum][maxlen], int count) {
    char key[maxlen];

    printf("Enter keyword to search: ");
    fgets(key, maxlen, stdin);
    key[strcspn(key, "\n")] = 0;

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(arr[i], key)) {
            printf("Found: %s\n", arr[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No matching level found.\n");
}

int main() {
    char levels[maxlevelnum][maxlen];
    int count = 0;
    int choice;

    loadLevels(levels, &count);

    while (1) {
        printf("\n--- LEVEL MANAGER PROCESSER ---\n");
        printf("---1. Add Level---\n");
        printf("---2. Search Level---\n");
        printf("---3. Update Level---\n");
        printf("---4. Delete Level---\n");
        printf("---5. Exit---\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();  //this is basically done so to remove new line character

        if (choice == 5) break;

        switch (choice) {
            case 1: addLevel(levels, &count); break;
            case 2: searchLevel(levels, count); break;
            case 3: updateLevel(levels, count); break;
            case 4: deleteLevel(levels, &count); break;
        }
    }

    saveLevels(levels, count);

    return 0;
}
