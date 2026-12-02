#include <stdio.h>

/* Same pair-checking idea as original.c, but WITHOUT the bestForBuy array.
   Each profit is compared straight against one running maximum.
   Time stays O(n^2); auxiliary space drops from O(n) to O(1). */
int maxProfit(int *prices, int pricesSize) {
    int maxProfitFound = 0;
    for (int buy = 0; buy < pricesSize; buy++) {
        for (int sell = buy + 1; sell < pricesSize; sell++) {
            int profit = prices[sell] - prices[buy];
            if (profit > maxProfitFound) {
                maxProfitFound = profit;
            }
        }
    }
    return maxProfitFound;
}

int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};
    int prices2[] = {7, 6, 4, 3, 1};
    int prices3[] = {5};
    int prices4[] = {3, 8, 1, 4};

    printf("Test 1: %d (expected 5)\n", maxProfit(prices1, 6));
    printf("Test 2: %d (expected 0)\n", maxProfit(prices2, 5));
    printf("Test 3: %d (expected 0)\n", maxProfit(prices3, 1));
    printf("Test 4: %d (expected 5)\n", maxProfit(prices4, 4));
    return 0;
}
