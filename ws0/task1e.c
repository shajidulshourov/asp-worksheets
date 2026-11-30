#include <stdio.h>

void swap(void *x, void *y) {
    int *a = (int *)x;
    int *b = (int *)y;
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int p = 5;
    int q = 9;

    printf("before: p = %d, q = %d\n", p, q);
    swap(&p, &q);
    printf("after:  p = %d, q = %d\n", p, q);
    return 0;
}
