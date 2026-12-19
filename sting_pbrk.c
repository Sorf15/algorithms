#include <stdio.h>
#include <stdlib.h>

char *my_strpbrk(const char *s, const char *accept) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        for (size_t j = 0; accept[j] != '\0'; j++) {
            if (s[i] == accept[j]) {
                return (char *)(s + i);
            }
        }
    }

    return NULL;
}

int main(void) {
    char *str = NULL;
    size_t n = 0;
    ssize_t len = getline(&str, &n, stdin);
    
    if (len == -1) {
        free(str);
        return -1;
    }

    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }

    char *str2 = NULL;
    size_t n2 = 0;
    ssize_t len2 = getline(&str2, &n2, stdin);
    
    if (len2 == -1) {
        free(str);
        free(str2);
        return -1;
    }

    while (len2 > 0 && (str2[len2 - 1] == '\n' || str2[len2 - 1] == '\r')) {
        str2[--len2] = '\0';
    }

    char* match = my_strpbrk(str, str2);
    if (match != NULL) {
        printf("First delim: '%c'\n", *match);
    } else {
        printf("No matches!\n");
    }

    free(str);
    free(str2);
    return 0;
}