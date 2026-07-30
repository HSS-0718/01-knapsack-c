#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CAPACITY 10000

/* 二维动态规划解法：可回溯找出选中的物品 */
int knapsack_2d(int *weights, int *values, int n, int capacity, int *selected) {
    /* dp[i][w] 表示前 i 个物品、容量为 w 时的最大价值 */
    static int dp[MAX_ITEMS + 1][MAX_CAPACITY + 1];
    memset(dp, 0, sizeof(dp));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            /* 不选第 i 个物品 */
            dp[i][w] = dp[i - 1][w];
            /* 选第 i 个物品（前提是装得下） */
            if (weights[i - 1] <= w) {
                int take = dp[i - 1][w - weights[i - 1]] + values[i - 1];
                if (take > dp[i][w]) {
                    dp[i][w] = take;
                }
            }
        }
    }

    /* 回溯找出选中的物品 */
    if (selected != NULL) {
        int w = capacity;
        for (int i = n; i >= 1; i--) {
            if (dp[i][w] != dp[i - 1][w]) {
                selected[i - 1] = 1;  /* 选中第 i 个物品 */
                w -= weights[i - 1];
            } else {
                selected[i - 1] = 0;
            }
        }
    }

    return dp[n][capacity];
}

/* 一维动态规划解法：空间优化为 O(capacity) */
int knapsack_1d(int *weights, int *values, int n, int capacity) {
    static int dp[MAX_CAPACITY + 1];
    memset(dp, 0, sizeof(dp));

    for (int i = 0; i < n; i++) {
        /* 逆序遍历，避免重复选取同一物品 */
        for (int w = capacity; w >= weights[i]; w--) {
            int take = dp[w - weights[i]] + values[i];
            if (take > dp[w]) {
                dp[w] = take;
            }
        }
    }

    return dp[capacity];
}

void print_items(int *weights, int *values, int *selected, int n) {
    printf("\n%-8s %-10s %-10s %-10s\n", "Item", "Weight", "Value", "Selected");
    printf("----------------------------------------\n");
    int total_weight = 0, total_value = 0;
    for (int i = 0; i < n; i++) {
        printf("%-8d %-10d %-10d %-10s\n",
               i + 1, weights[i], values[i],
               selected[i] ? "Yes" : "No");
        if (selected[i]) {
            total_weight += weights[i];
            total_value += values[i];
        }
    }
    printf("----------------------------------------\n");
    printf("Total weight: %d\n", total_weight);
    printf("Total value: %d\n", total_value);
}

void usage(const char *prog) {
    printf("Usage: %s [capacity] [mode]\n", prog);
    printf("  capacity : backpack capacity (default: 50)\n");
    printf("  mode     : 1=2D DP with backtracking (default)\n");
    printf("             2=1D DP space optimized\n");
    printf("\nExample:\n");
    printf("  %s 50 1     # solve with capacity 50, 2D DP\n", prog);
    printf("  %s 50 2     # solve with capacity 50, 1D DP\n", prog);
}

int main(int argc, char *argv[]) {
    /* 默认测试用例 */
    int weights[] = {2, 3, 4, 5, 9, 6, 7, 8};
    int values[]  = {3, 4, 5, 8, 10, 7, 9, 11};
    int n = sizeof(weights) / sizeof(weights[0]);

    int capacity = 50;
    int mode = 1;

    if (argc >= 2) {
        capacity = atoi(argv[1]);
        if (capacity <= 0) {
            fprintf(stderr, "Error: capacity must be positive.\n");
            return 1;
        }
    }
    if (argc >= 3) {
        mode = atoi(argv[2]);
        if (mode != 1 && mode != 2) {
            fprintf(stderr, "Error: mode must be 1 or 2.\n");
            usage(argv[0]);
            return 1;
        }
    }
    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        usage(argv[0]);
        return 0;
    }

    printf("=== 0/1 Knapsack Problem ===\n");
    printf("Number of items: %d\n", n);
    printf("Backpack capacity: %d\n", capacity);
    printf("Algorithm: %s\n", mode == 1 ? "2D DP with backtracking" : "1D DP space optimized");

    if (mode == 1) {
        int selected[MAX_ITEMS] = {0};
        int max_value = knapsack_2d(weights, values, n, capacity, selected);
        printf("\nMaximum value: %d\n", max_value);
        print_items(weights, values, selected, n);
    } else {
        int max_value = knapsack_1d(weights, values, n, capacity);
        printf("\nMaximum value: %d\n", max_value);
        printf("(1D DP mode does not show selected items)\n");
    }

    return 0;
}
