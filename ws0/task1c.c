#include <stdio.h>

int same(int *a, int *b, int length) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int x[3] = {1, 2, 3};
    int y[3] = {1, 2, 3};
    int z[3] = {1, 2, 9};

    printf("x vs y (expect 1): %d\n", same(x, y, 3));
    printf("x vs z (expect 0): %d\n", same(x, z, 3));
    printf("NULL   (expect 0): %d\n", same(NULL, y, 3));
    return 0;
}
