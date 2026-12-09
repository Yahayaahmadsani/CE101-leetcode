#include <stdio.h>

/* One pass; keeps only the lowest earlier price and best profit. */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;

    int minPrice = prices[0];
    int maxProfitFound = 0;
    for (int day = 1; day < pricesSize; day++) {
        int profit = prices[day] - minPrice;
        if (profit > maxProfitFound) maxProfitFound = profit;
        if (prices[day] < minPrice) minPrice = prices[day];
    }
    return maxProfitFound;
}

int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};
    int prices2[] = {7, 6, 4, 3, 1};
    int prices3[] = {5};
    int prices4[] = {3, 8, 2, 10, 1, 6};
    int n1 = (int)(sizeof(prices1) / sizeof(prices1[0]));
    int n2 = (int)(sizeof(prices2) / sizeof(prices2[0]));
    int n3 = (int)(sizeof(prices3) / sizeof(prices3[0]));
    int n4 = (int)(sizeof(prices4) / sizeof(prices4[0]));

    printf("Test 1: %d\n", maxProfit(prices1, n1));
    printf("Test 2: %d\n", maxProfit(prices2, n2));
    printf("Extra 1 (one day): %d\n", maxProfit(prices3, n3));
    printf("Extra 2: %d\n", maxProfit(prices4, n4));
    return 0;
}
