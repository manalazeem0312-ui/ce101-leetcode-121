#include <stdio.h>

/* Same algorithm as original.c, plus printf lines that build the trace
   table (Q3d) and two new test inputs (Q3e). The logic is unchanged. */
int maxProfit(int *prices, int pricesSize, int verbose) {
    if (pricesSize < 2) {
        return 0;
    }
    int bestForBuy[pricesSize];
    for (int buy = 0; buy < pricesSize; buy++) {
        bestForBuy[buy] = 0;
        for (int sell = buy + 1; sell < pricesSize; sell++) {
            int profit = prices[sell] - prices[buy];
            if (profit > bestForBuy[buy]) {
                bestForBuy[buy] = profit;
            }
        }
        if (verbose)
            printf("  buy=%d (price %d) -> bestForBuy[%d] = %d\n",
                   buy, prices[buy], buy, bestForBuy[buy]);
    }
    int maxProfitFound = 0;
    for (int i = 0; i < pricesSize; i++) {
        if (bestForBuy[i] > maxProfitFound) {
            maxProfitFound = bestForBuy[i];
        }
        if (verbose)
            printf("  i=%d: maxProfitFound = %d\n", i, maxProfitFound);
    }
    return maxProfitFound;
}

int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};
    int prices2[] = {7, 6, 4, 3, 1};
    int prices3[] = {5};            /* edge case: only one price */
    int prices4[] = {3, 8, 1, 4};   /* highest price comes before lowest */

    printf("Trace of Test 1 {7, 1, 5, 3, 6, 4}:\n");
    printf("Test 1 {7, 1, 5, 3, 6, 4}: %d\n", maxProfit(prices1, 6, 1));
    printf("Test 2 {7, 6, 4, 3, 1}:    %d\n", maxProfit(prices2, 5, 0));
    printf("Test 3 {5}:                %d   (edge case, expected 0)\n", maxProfit(prices3, 1, 0));
    printf("Test 4 {3, 8, 1, 4}:       %d   (expected 5, not 8-1=7)\n", maxProfit(prices4, 4, 0));
    return 0;
}
