#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define maxaffirmation 100
#define maxlen 200

// ----- Function Prototypes -----
int loadAffirmations(char arr[][maxlen]);
void saveAffirmations(char arr[][maxlen], int count);
int wordCount(char *str);
void addAffirmation(char arr[][maxlen], int *count);
void updateAffirmation(char arr[][maxlen], int count);
void deleteAffirmation(char arr[][maxlen], int *count);
void searchAffirmation(char arr[][maxlen], int count);

// --------------------------------

int main() {
    char affirm[maxaffirmation][maxlen];
    int count = loadAffirmations(affirm);

    printf("Loaded %d affirmations.\n", count);

    while (1) {
        printf("\n====== Wellness App Menu ======\n");
        printf("1. Add Affirmation\n");
        printf("2. Update Affirmation\n");
        printf("3. Delete Affirmation\n");
        printf("4. Search\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        char ch[10];
        fgets(ch, 10, stdin);

        if (strcmp(ch, "-1\n") == 0 || atoi(ch) == 5)
            break;

        switch (atoi(ch)) {
            case 1: addAffirmation(affirm, &count); break;
            case 2: updateAffirmation(affirm, count); break;
            case 3: deleteAffirmation(affirm, &count); break;
            case 4: searchAffirmation(affirm, count); break;
            default: printf("Invalid choice.\n");
        }
    }

    saveAffirmations(affirm, count);
    printf("All changes saved to affirm.txt\n");
    return 0;
}

int loadAffirmations(char arr[][maxlen]) {
    FILE *f = fopen("affirm.txt", "r");
    if (!f) {
        printf("File not found. Starting with empty list.\n");
        return 0;
    }

    int count = 0;
    while (fgets(arr[count], maxlen, f) != NULL && count < maxaffirmation) {
        arr[count][strcspn(arr[count], "\n")] = 0;
        count++;
    }

    fclose(f);
    return count;
}

void saveAffirmations(char arr[][maxlen], int count) {
    FILE *f = fopen("affirm.txt", "w");
    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", arr[i]);
    fclose(f);
}

int wordCount(char *str) {
    int count = 0;
    char copy[maxlen];
    strcpy(copy, str);

    char *token = strtok(copy, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void addAffirmation(char arr[][maxlen], int *count) {
    if (*count >= maxaffirmation) {
        printf("Limit reached.\n");
        return;
    }

    char temp[maxlen];
    printf("Enter new affirmation: ");
    fgets(temp, maxlen, stdin);
    temp[strcspn(temp, "\n")] = 0;

    if (wordCount(temp) > 7) {
        printf("Affirmation too long (max 7 words).\n");
        return;
    }

    strcpy(arr[*count], temp);
    (*count)++;

    printf("Added!\n");
}

void updateAffirmation(char arr[][maxlen], int count) {
    char old[maxlen];
    printf("Enter affirmation to update: ");
    fgets(old, maxlen, stdin);
    old[strcspn(old, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(arr[i], old) == 0) {
            char newLine[maxlen];
            printf("Enter new affirmation: ");
            fgets(newLine, maxlen, stdin);
            newLine[strcspn(newLine, "\n")] = 0;

            if (wordCount(newLine) > 7) {
                printf("Too long (max 7 words).\n");
                return;
            }

            strcpy(arr[i], newLine);
            printf("Updated!\n");
            return;
        }
    }

    printf("Affirmation not found.\n");
}


void deleteAffirmation(char arr[][maxlen], int *count) {
    char name[maxlen];

    printf("Enter affirmation to delete: ");
    fgets(name, maxlen, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcmp(arr[i], name) == 0) {

            for (int j = i; j < *count - 1; j++)
                strcpy(arr[j], arr[j + 1]);

            (*count)--;
            printf("Deleted!\n");
            return;
        }
    }

    printf("Not found.\n");
}


void searchAffirmation(char arr[][maxlen], int count) {
    char key[maxlen];
    printf("Enter phrase to search: ");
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
        printf("No matches found.\n");
}

