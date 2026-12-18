#include <stdio.h>
#include <inttypes.h>

void xor_me(uint32_t* arr1, uint8_t* key, size_t n, size_t k) {
    if (arr1 == NULL || key == NULL || k == 0) {
        return;
    }

    size_t size = n * sizeof(uint32_t) / sizeof(uint8_t);
    uint8_t *ptr = (uint8_t*) arr1;
    for (size_t i = 0; i < size; i++) {
        size_t pos = (i % k);
        ptr[i] ^= key[pos];
    }
}

int main() {
    uint32_t arr1[] = {4234,UINT32_MAX,233444,0,23423,45444,234,54654,645,3,5,9,23,65,9,6,2,4,8,54,2,3,867,3,234};
    uint8_t key[] = {12,3,57,33,111,255,0}; 
    size_t n = sizeof(arr1) / sizeof(*arr1);
    size_t k = sizeof(key) / sizeof(*key);

    for (size_t i = 0; i < n; i++) {
        printf("%"PRIu32" ", arr1[i]);
    }
    printf("\n\n");

    xor_me(arr1, key, n, k);
    xor_me(arr1, key, n, k);

    for (size_t i = 0; i < n; i++) {
        printf("%"PRIu32" ", arr1[i]);
    }
    return 0;
}

