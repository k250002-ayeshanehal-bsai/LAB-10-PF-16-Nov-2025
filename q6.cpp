#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXNOTES 50
#define MAXLEN 80

void loadNotes(char notes[][MAXLEN], int *count) {
    FILE *file = fopen("episodes.txt", "r");
    if (!file) return;

    while (*count < MAXNOTES && fgets(notes[*count], MAXLEN, file)) {
        notes[*count][strcspn(notes[*count], "\n")] = '\0';
        (*count)++;
    }
    fclose(file);
}

void saveNotes(char notes[][MAXLEN], int count) {
    FILE *file = fopen("episodes.txt", "w");
    for (int i = 0; i < count; i++)
        fprintf(file, "%s\n", notes[i]);
    fclose(file);
}

void displayNotes(char notes[][MAXLEN], int count) {
    if (count == 0) {
        printf("\nNo notes stored yet.\n");
        return;
    }
    printf("\n--- Current Episo

