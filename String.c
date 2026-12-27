#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "String.h"

void join(char *result, char arr[][10], int n, const char *sep) {
    result[0] = '\0';  

    for (int i = 0; i < n; i++) {
        strcat(result, arr[i]);  
        if (i < n - 1) {
            strcat(result, sep); 
        }
    }
}


void trim(char *str) {
    char *start = str;
    while (isspace((unsigned char)*start)) start++; 

    char *end = str + strlen(str) - 1;
    while (end >= start && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
    if (start != str) memmove(str, start, end - start + 2); 
}

void toUpper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void replace(char *str, const char *search, const char *replace) {
    char buffer[1000];
    char *pos = strstr(str, search); 
    if (pos == NULL) return;  
	
    int lenBefore = pos - str;
    strncpy(buffer, str, lenBefore);
    buffer[lenBefore] = '\0';
    strcat(buffer, replace);
    strcat(buffer, pos + strlen(search));
    strcpy(str, buffer);
}

void capitalize(char *str) {
    int newWord = 1;  

    for (int i = 0; str[i] != '\0'; i++) {
        if (isspace((unsigned char)str[i])) {
            newWord = 1; 
        } else {
            if (newWord) {
                str[i] = toupper((unsigned char)str[i]);
                newWord = 0;
            }
        }
    }
}

void swapcase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isupper((unsigned char)str[i])) {
            str[i] = tolower((unsigned char)str[i]);
        } else if (islower((unsigned char)str[i])) {
            str[i] = toupper((unsigned char)str[i]);
        }
    }
}

int find(const char *str, const char *substr) {
    char *pos = strstr(str, substr); 
    if (pos == NULL) {
        return -1; 
    }
    return (int)(pos - str);  
}

int count(const char *str, const char *substr) {
    int count = 0;
	
    const char *pos = str;
    while ((pos = strstr(pos, substr)) != NULL) {
        count++;
        pos += strlen(substr); 
    }

    return count;
}