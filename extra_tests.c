#define main starter_main
#include "original.c"
#undef main

int main(void) {
    int oneDay[] = {5};
    int mixed[] = {3, 8, 2, 10, 1, 6};
    int n1 = (int)(sizeof(oneDay) / sizeof(oneDay[0]));
    int n2 = (int)(sizeof(mixed) / sizeof(mixed[0]));
    printf("Extra 1 (one day): %d\n", maxProfit(oneDay, n1));
    printf("Extra 2: %d\n", maxProfit(mixed, n2));
    return 0;
}
