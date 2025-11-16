#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define maximumtags 40
#define maxlength 80
#define minimumwords 5
#define maximumwords 7


void loadTags(char tags[][maxlength], int *count);
void saveTags(char tags[][maxlength], int count);
void displayTags(char tags[][maxlength], int count);
void addTag(char tags[][maxlength], int *count);
void deleteTag(char tags[][maxlength], int *count);
void updateTag(char tags[][maxlength], int count);
void searchTags(char tags[][maxlength], int count);
int countWords(char *str);
int isValidTag(char *tag);


int main() {
    char tags[maximumtags][maxlength];
    int count = 0;
    int choice;

    loadTags(tags, &count);

    while (1) {
        printf("\n--- PHOTO TAG MANAGER ---\n");
        printf("1. Display all tags\n");
        printf("2. Add new tag\n");
        printf("3. Delete a tag\n");
        printf("4. Update a tag\n");
        printf("5. Search for tags\n");
        printf("Enter -1 to exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar();  

        if (choice == -1) {
            saveTags(tags, count);
            printf("All changes saved. Exiting...\n");
            break;
        }

        switch (choice) {
            case 1: displayTags(tags, count); break;
            case 2: addTag(tags, &count); break;
            case 3: deleteTag(tags, &count); break;
            case 4: updateTag(tags, count); break;
            case 5: searchTags(tags, count); break;
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}


void loadTags(char tags[][maxlength], int *count) {
    FILE *fp = fopen("tags.txt", "r");
    if (!fp) return;

    while (*count < maximumtags && fgets(tags[*count], maxlength, fp)) {
        tags[*count][strcspn(tags[*count], "\n")] = '\0';
        (*count)++;
    }
    fclose(fp);
}


void saveTags(char tags[][maxlength], int count) {
    FILE *fp = fopen("tags.txt", "w");
    if (!fp) {
        printf("Error opening file to save!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", tags[i]);
    }

    fclose(fp);
}


void displayTags(char tags[][maxlength], int count) {
    if (count == 0) {
        printf("No tags available.\n");
        return;
    }

    printf("\n--- ALL TAGS ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, tags[i]);
    }
}


void addTag(char tags[][maxlength], int *count) {
    if (*count >= maximumtags) {
        printf("Tag storage is full!\n");
        return;
    }

    char newTag[maxlength];
    printf("Enter new tag: ");
    fgets(newTag, maxlength, stdin);
    newTag[strcspn(newTag, "\n")] = '\0';

    if (!isValidTag(newTag)) {
        printf("Tag must be between %d and %d words.\n", minimumwords, maximumwords);
        return;
    }

    strcpy(tags[*count], newTag);
    (*count)++;

    printf("Tag added successfully!\n");
}

// ------------------ DELETE A TAG ------------------
void deleteTag(char tags[][maxlength], int *count) {
    int index;
    displayTags(tags, *count);

    printf("Enter tag number to delete: ");
    scanf("%d", &index);
    getchar();

    if (index < 1 || index > *count) {
        printf("Invalid tag number!\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        strcpy(tags[i], tags[i + 1]);
    }

    (*count)--;
    printf("Tag deleted.\n");
}


void updateTag(char tags[][maxlength], int count) {
    int index;
    displayTags(tags, count);

    printf("Enter tag number to update: ");
    scanf("%d", &index);
    getchar();

    if (index < 1 || index > count) {
        printf("Invalid tag number!\n");
        return;
    }

    char newTag[maxlength];
    printf("Enter updated tag: ");
    fgets(newTag, maxlength, stdin);
    newTag[strcspn(newTag, "\n")] = '\0';

    if (!isValidTag(newTag)) {
        printf("Tag must be between %d and %d words.\n", minimumwords, maximumwords);
        return;
    }

    strcpy(tags[index - 1], newTag);
    printf("Tag updated successfully!\n");
}


void searchTags(char tags[][maxlength], int count) {
    char phrase[maxlength];
    printf("Enter phrase to search: ");
    fgets(phrase, maxlength, stdin);
    phrase[strcspn(phrase, "\n")] = '\0';

    printf("\n--- SEARCH RESULTS ---\n");
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(tags[i], phrase)) {
            printf("%d. %s\n", i + 1, tags[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching tags found.\n");
    }
}


int countWords(char *str) {
    int count = 0;
    char temp[maxlength];
    strcpy(temp, str);

    char *token = strtok(temp, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}


int isValidTag(char *tag) {
    int words = countWords(tag);
    return (words >= minimumwords && words <= maximumwords);
}

