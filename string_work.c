#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

int palindrome(const char *s) {
    if (s == NULL) {
        return 0;
    }
    size_t len = strlen(s);
    size_t half = len / 2;

    for (size_t i = 0; i < half; i++) {
        if (s[i] != s[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

// "dads  dasdadsa   dasdasds dsdad   "
char **split(const char *s, char c) {
    if (s == NULL) {
        return NULL;
    }

    size_t size = 2;
    size_t len = strlen(s);

    for (size_t i = 0; i + 1 < len; i++) {
        if ((s[i] == c) && (s[i + 1] != c)) {
            size++;
        }
    }

    char **res_arr = malloc(sizeof(char*) * size);
    if (res_arr == NULL) {
        return NULL;
    }

    size_t index = 0;
    const char *prev = s;
    const char *end = s + len;
    while (prev < end) {
        const char *ptr = strchr(prev, c);
        if (prev == ptr) {
            prev++;
            continue;
        }

        if (ptr == NULL) {
            ptr = end;
        }

        ptrdiff_t split_len = ptr - prev;
        char* word = malloc(split_len + 1);
        if (word == NULL) {
            for (size_t i = 0; i < index; i++) {
                free(res_arr[i]);
            }
            free(res_arr);
            return NULL;
        }
        memcpy(word, prev, split_len);
        word[split_len] = '\0';
        res_arr[index++] = word;
        prev = ptr;
    }

    res_arr[index] = NULL;
    return res_arr;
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

    printf("Is palindrome: %d\n", palindrome(str));

    char **split_string = split(str, ' ');
    if (split_string != NULL) {
        for (size_t i = 0; split_string[i] != NULL; i++) {
            printf("\"%s\" ", split_string[i]);
            free(split_string[i]);
        }

        free(split_string);
    }

    free(str);
    return 0;
}