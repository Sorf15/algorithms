#include <stdio.h>
#include <inttypes.h>

#define CHAR_BIT sizeof(char) * 8

void print_mem_bin(void *ptr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        char c = *((char *) ptr + i);
        for (ssize_t j = CHAR_BIT - 1; j >= 0; j--) {
            char bit = (c &(0x1 << j)) >> j; 
            putchar('0' + bit);
        }
        putchar(' ');
    }
}


int main(void) {
    uint32_t arr[3] = {0xffffffff, 0x0, 0x12345678};
    size_t len = sizeof(arr);
    print_mem_bin(arr, len);
}