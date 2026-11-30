#include <stdio.h>

int main(void) {
    FILE *fp = fopen("foo.txt", "r");
    if (fp == NULL) {
        printf("Could not open foo.txt\n");
        return 1;
    }

    int number;
    int sum = 0;
    while (fscanf(fp, "%d", &number) == 1) {
        sum = sum + number;
    }

    fclose(fp);
    printf("Sum is %d\n", sum);
    return 0;
}
