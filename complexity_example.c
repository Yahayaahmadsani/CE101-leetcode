#include <stdio.h>

int main(void) {
    int sizes[] = {10, 100, 1000};
    for (int k = 0; k < 3; k++) {
        int n = sizes[k];
        long long steps = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                steps++; /* Count this simple operation. */
            }
        }
        printf("n=%d: %lld counted steps\n", n, steps);
    }
    return 0;
}
