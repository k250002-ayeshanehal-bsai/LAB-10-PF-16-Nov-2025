#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define maxsong 10
#define maxcharlen 150

void loadsong(char songarr[maxsong][maxcharlen], int *count) {
    FILE *f = fopen("playlist.txt", "r");
    if (!f) return;

    while (fgets(songarr[*count], maxcharlen, f)) {
        songarr[*count][strcspn(songarr[*count], "\n")] = 0;
        (*count)++;
    }

    fclose(f);
}

void savesong(char songarr[maxsong][maxcharlen], int count) {
    FILE *f = fopen("playlist.txt", "w");

    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", songarr[i]);

    fclose(f);
}

void addSong(char arr[maxsong][maxcharlen], int *count) {
    if (*count >= maxsong) {
        printf("Playlist full.\n");
        return;
    }

    printf("Enter new song title: ");
    fgets(arr[*count], maxcharlen, stdin);
    arr[*count][strcspn(arr[*count], "\n")] = 0;

    (*count)++;
}

void deleteSong(char songarr[maxsong][maxcharlen], int *count) {
    char name[maxcharlen];

    printf("Enter song to delete: ");
    fgets(name, maxcharlen, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < *count; i++) {
        if (strcmp(songarr[i], name) == 0) {
            // shift left
            for (int j = i; j < *count - 1; j++)
                strcpy(songarr[j], songarr[j + 1]);

            (*count)--;
            printf("Deleted.\n");
            return;
        }
    }

    printf("Not found.\n");
}

void updateSong(char songarr[maxsong][maxcharlen], int count) {
    char old[maxcharlen];

    printf("Enter song to update: ");
    fgets(old, maxcharlen, stdin);
    old[strcspn(old, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(songarr[i], old) == 0) {
            printf("Enter new title: ");
            fgets(songarr[i], maxcharlen, stdin);
            songarr[i][strcspn(songarr[i], "\n")] = 0;
            return;
        }
    }

    printf("Not found.\n");
}

void searchSong(char songarr[maxsong][maxcharlen], int count) {
    char key[maxcharlen];

    printf("Enter title to search: ");
    fgets(key, maxcharlen, stdin);
    key[strcspn(key, "\n")] = 0;

    for (int i = 0; i < count; i++)
        if (strstr(songarr[i], key))
            printf("Found: %s\n", songarr[i]);
}

void sortSongs(char songarr[maxsong][maxcharlen], int count) {
    char temp[maxcharlen];

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(songarr[i], songarr[j]) > 0) {
                strcpy(temp, songarr[i]);
                strcpy(songarr[i], songarr[j]);
                strcpy(songarr[j], temp);
            }
        }
    }
}

int main() {

    char songarr[maxsong][maxcharlen];
    int count = 0, choice;

    loadsong(songarr, &count);

    while (1) {
        printf("\n1.Add\n2.Delete\n3.Update\n4.Search\n5.Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 5) break;

        switch (choice) {
            case 1: addSong(songarr, &count); break;
            case 2: deleteSong(songarr, &count); break;
            case 3: updateSong(songarr, count); break;
            case 4: searchSong(songarr, count); break;
        }
    }

    sortSongs(songarr, count);
    savesong(songarr, count);

    return 0;
}

