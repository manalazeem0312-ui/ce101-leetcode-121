#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Times original (O(n^2)) vs one-pass (O(n)) on the same random prices. */
static int maxProfitOriginal(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;
    int *bestForBuy = malloc((size_t)pricesSize * sizeof *bestForBuy); /* heap: avoids stack limit */
    for (int buy = 0; buy < pricesSize; buy++) {
        bestForBuy[buy] = 0;
        for (int sell = buy + 1; sell < pricesSize; sell++) {
            int profit = prices[sell] - prices[buy];
            if (profit > bestForBuy[buy]) bestForBuy[buy] = profit;
        }
    }
    int m = 0;
    for (int i = 0; i < pricesSize; i++) if (bestForBuy[i] > m) m = bestForBuy[i];
    free(bestForBuy);
    return m;
}

static int maxProfitFast(int *prices, int pricesSize) {
    if (pricesSize < 2) return 0;
    int minPrice = prices[0], best = 0;
    for (int day = 1; day < pricesSize; day++) {
        int profit = prices[day] - minPrice;
        if (profit > best) best = profit;
        if (prices[day] < minPrice) minPrice = prices[day];
    }
    return best;
}

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(void) {
    int sizes[] = {1000, 10000, 100000};
    srand(42);
    for (int k = 0; k < 3; k++) {
        int n = sizes[k];
        int *p = malloc((size_t)n * sizeof *p);
        for (int i = 0; i < n; i++) p[i] = 1 + rand() % 10000;

        double t0 = now();
        int a = maxProfitOriginal(p, n);
        double t1 = now();
        int reps = 1000, b = 0;
        for (int r = 0; r < reps; r++) b = maxProfitFast(p, n);
        double t2 = now();

        printf("n=%7d  original %10.3f ms   one-pass %8.4f ms   same answer: %s (%d)\n",
               n, (t1 - t0) * 1e3, (t2 - t1) * 1e3 / reps, a == b ? "yes" : "NO", a);
        free(p);
    }
    return 0;
}
