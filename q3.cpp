#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define maxrecipenum 40
#define maxlen 150

int loadRecipes(char arr[][maxlen]) {
    FILE *f = fopen("recipes.txt", "r");
    if (!f) {
        printf("No existing file found. Starting fresh.\n");
        return 0;
    }

    int count = 0;
    while (fgets(arr[count], maxlen, f) != NULL && count < maxrecipenum) {
        arr[count][strcspn(arr[count], "\n")] = 0;  // Remove newline
        count++;
    }

    fclose(f);
    return count;
}

void saveRecipes(char arr[][maxlen], int count) {
    FILE *f = fopen("recipes.txt", "w");

    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", arr[i]);

    fclose(f);
}

void addRecipe(char arr[][maxlen], int *count) {
    if (*count >= maxrecipenum) {
        printf("Maximum number of recipes stored.\n");
        return;
    }

    printf("Enter new recipe name: ");
    fgets(arr[*count], maxlen, stdin);
    arr[*count][strcspn(arr[*count], "\n")] = 0;

    (*count)++;
    printf("Recipe added!\n");
}

void updateRecipe(char arr[][maxlen], int count) {
    char name[maxlen];
    printf("Enter name of recipe to update: ");
    fgets(name, maxlen, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(arr[i], name) == 0) {
            printf("Enter new recipe name: ");
            fgets(arr[i], maxlen, stdin);
            arr[i][strcspn(arr[i], "\n")] = 0;
            printf("--Recipe updated!--\n");
            return;
        }
    }
    printf("Recipe not found.\n");
}

void deleteRecipe(char arr[][maxlen], int *count) {
    char name[maxlen];
    printf("Enter recipe name to delete: ");
    fgets(name, maxlen, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcmp(arr[i], name) == 0) {

            for (int j = i; j < *count - 1; j++)
                strcpy(arr[j], arr[j + 1]);

            (*count)--;
            printf("Recipe deleted!\n");
            return;
        }
    }

    printf("Recipe not found.\n");
}

void searchRecipe(char arr[][maxlen], int count) {
    char key[maxlen];
    printf("Enter keyword to search: ");
    fgets(key,maxlen,stdin);
    key[strcspn(key, "\n")] = 0;

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(arr[i], key)) {
            printf("Found: %s\n", arr[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No matching recipes.\n");
}

void sortRecipes(char arr[][maxlen], int count) {
    char temp[maxlen];

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }
        }
    }
}

int main(){
	
    char recipes[maxrecipenum][maxlen];
    int count = loadRecipes(recipes);

    printf("Loaded %d recipes.\n", count);

    while (1) {
        printf("\n======== Cooking Assistant Menu ========\n");
        printf("1. Add New Recipe\n");
        printf("2. Update Recipe\n");
        printf("3. Delete Recipe\n");
        printf("4. Search Recipes\n");
        printf("5. Exit\n");
        printf("Enter your choice (-1 to exit): ");

        char choice[10];
        fgets(choice, 10, stdin);

        if (strcmp(choice, "-1\n") == 0)
            break;

        switch (atoi(choice)) {
            case 1: addRecipe(recipes, &count); break;
            case 2: updateRecipe(recipes, count); break;
            case 3: deleteRecipe(recipes, &count); break;
            case 4: searchRecipe(recipes, count); break;
            case 5: goto EXIT_PROGRAM;
            default: printf("Invalid choice.\n");
        }
    }

EXIT_PROGRAM:
    sortRecipes(recipes, count);
    saveRecipes(recipes, count);

    printf("\nRecipes saved! Program ending.\n");
    return 0;


}



    

