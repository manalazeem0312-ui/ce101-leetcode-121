#include <stdio.h>
#include <stdlib.h>

/* LeetCode 121, one pass: O(n) time, O(1) extra space.
   Idea: walking left to right, remember the cheapest price seen so far.
   Selling today can only be paired with an earlier (or same-day) buy,
   so today's best profit is prices[day] - minPrice. */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) {
        return 0;
    }
    int minPrice = prices[0];   /* cheapest buy day seen so far */
    int best = 0;               /* best profit seen so far */

    for (int day = 1; day < pricesSize; day++) {
        int profit = prices[day] - minPrice;   /* sell today */
        if (profit > best) {
            best = profit;
        }
        if (prices[day] < minPrice) {          /* cheaper buy for later days */
            minPrice = prices[day];
        }
    }
    return best;
}

/* Reference answer: check every (buy, sell) pair, no extra array. */
static int bruteForce(const int *prices, int n) {
    int best = 0;
    for (int buy = 0; buy < n; buy++)
        for (int sell = buy + 1; sell < n; sell++)
            if (prices[sell] - prices[buy] > best)
                best = prices[sell] - prices[buy];
    return best;
}

int main(void) {
    int prices1[] = {7, 1, 5, 3, 6, 4};
    int prices2[] = {7, 6, 4, 3, 1};
    int prices3[] = {5};
    int prices4[] = {3, 8, 1, 4};
    int prices5[] = {2, 4, 1};
    int prices6[] = {1, 2};

    printf("Test 1: %d (expected 5)\n", maxProfit(prices1, 6));
    printf("Test 2: %d (expected 0)\n", maxProfit(prices2, 5));
    printf("Test 3: %d (expected 0)\n", maxProfit(prices3, 1));
    printf("Test 4: %d (expected 5)\n", maxProfit(prices4, 4));
    printf("Test 5: %d (expected 2)\n", maxProfit(prices5, 3));
    printf("Test 6: %d (expected 1)\n", maxProfit(prices6, 2));
    printf("Test 7: %d (expected 0, empty array)\n", maxProfit(NULL, 0));

    /* Random cross-check against the brute-force answer. */
    int arr[50], mismatches = 0;
    srand(121);
    for (int t = 0; t < 10000; t++) {
        int n = rand() % 50;
        for (int i = 0; i < n; i++) arr[i] = rand() % 100;
        if (maxProfit(arr, n) != bruteForce(arr, n)) mismatches++;
    }
    printf("Random cross-check: 10000 arrays, %d mismatches\n", mismatches);
    return 0;
}
