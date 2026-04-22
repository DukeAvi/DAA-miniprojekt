#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 600
#define MAX_W 200

static int dp[MAX_ITEMS + 1][MAX_W + 1];

static void task1(void);
static int knapsack(const int *weights, const int *values, int n, int W);
static int traceback(const int *weights, int n, int W, int *selected);
static void task2_3_and_cfo(void);
static void task4(void);
static void task5(void);

int main(void) {
    srand(42);
    task1();
    task2_3_and_cfo();
    task4();
    task5();
    return 0;
}

// Task 1
static void task1(void) {
    printf("Task 1: Subproblem Definition & Recurrence\n");
    printf("Subproblem: dp[i][w] is the max return using a subset of the first i projects with budget w.\n");
    printf("Recurrence:\n");
    printf("dp[i][w] = dp[i-1][w] if w < weight[i]\n");
    printf("dp[i][w] = max(dp[i-1][w], value[i] + dp[i-1][w - weight[i]]) otherwise\n");
    printf("Base cases: dp[0][w] = 0 for all w, dp[i][0] = 0 for all i.\n\n");
}

// Task 2
static int knapsack(const int *weights, const int *values, int n, int W) {
    for (int i = 0; i <= n; i++)
        for (int w = 0; w <= W; w++)
            dp[i][w] = 0;

    for (int i = 1; i <= n; i++) {
        int wi = weights[i-1];
        int vi = values[i-1];
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (w >= wi) {
                int take = vi + dp[i-1][w-wi];
                if (take > dp[i][w]) dp[i][w] = take;
            }
        }
    }
    return dp[n][W];
}

// Task 3
static int traceback(const int *weights, int n, int W, int *selected) {
    int count = 0, w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected[count++] = i;
            w -= weights[i-1];
        }
    }
    for (int a = 0, b = count-1; a < b; a++, b--) {
        int tmp = selected[a];
        selected[a] = selected[b];
        selected[b] = tmp;
    }
    return count;
}

// Task 2 & 3
static void task2_3_and_cfo(void) {
    printf("Task 2 & 3: Complete DP Table & Traceback\n");
    int n = 4;
    int W = 8;
    int weights[] = {2, 3, 4, 5};
    int values[] = {3, 4, 5, 6};
    const char *names[] = {"P1", "P2", "P3", "P4"};

    int best = knapsack(weights, values, n, W);

    printf("DP Table:\n");
    printf("     ");
    for (int w = 0; w <= W; w++) printf("w=%-4d", w);
    printf("\n");
    for (int i = 0; i <= n; i++) {
        printf("i=%-2d ", i);
        for (int w = 0; w <= W; w++) printf("%-6d", dp[i][w]);
        printf("\n");
    }

    printf("\nOptimal return = %d\n", best);

    int selected[MAX_ITEMS];
    int cnt = traceback(weights, n, W, selected);

    printf("Selected projects: ");
    for (int i = 0; i < cnt; i++)
        printf("%s%s", names[selected[i]-1], i < cnt-1 ? "\n" : ", ");
    printf("\n");

    // CFO Question
    printf("CFO Question: Additional return for budget W+1 without full rerun\n");
    int new_w = W + 1;
    dp[0][new_w] = 0;
    for (int i = 1; i <= n; i++) {
        int wi = weights[i-1];
        int vi = values[i-1];
        dp[i][new_w] = dp[i-1][new_w];
        if (new_w >= wi) {
            int take = vi + dp[i-1][new_w - wi];
            if (take > dp[i][new_w]) dp[i][new_w] = take;
        }
    }
    printf("New max return for W=%d computed in O(n) time is %d.\n", new_w, dp[n][new_w]);
    printf("Additional return gained = %d\n\n", dp[n][new_w] - best);
}

// Task 4
static void task4(void) {
    printf("Task 4: Excluded Projects Analysis\n");
    int n = 4, W = 8;
    int weights[] = {2, 3, 4, 5};
    int values[] = {3, 4, 5, 6};
    const char *names[] = {"P1", "P2", "P3", "P4"};

    int selected[MAX_ITEMS];
    int cnt = traceback(weights, n, W, selected);
    int is_selected[MAX_ITEMS + 1] = {0};
    for (int i = 0; i < cnt; i++) is_selected[selected[i]] = 1;

    for (int i = 1; i <= n; i++) {
        if (is_selected[i]) continue;
        int wi = weights[i-1], vi = values[i-1];
        printf("Project %s (w=%d, v=%d)\n", names[i-1], wi, vi);
        if (wi > W) {
            printf("  -> Excluded: weight exceeds budget.\n");
        } else {
            printf("  -> Excluded: better alternative exists.\n");
            int take_val = vi + dp[i-1][W-wi];
            printf("     Taking it yields %d, which does not beat existing %d.\n", take_val, dp[i-1][W]);
        }
    }
    putchar('\n');
}

// Task 5
static void task5(void) {
    printf("Task 5: Experimental Runtime\n");
    int wts[500], vals[500];

    printf("Varying n (W=50 fixed):\n");
    printf("%-8s %-14s\n", "n", "Time (sec)");
    int ns[] = {5, 10, 20, 50, 100, 200, 500};
    int W_fixed = 50;
    for (int k = 0; k < 7; k++) {
        int n = ns[k];
        for (int i = 0; i < n; i++) { wts[i] = rand()%20+1; vals[i] = rand()%50+1; }
        clock_t t0 = clock();
        knapsack(wts, vals, n, W_fixed);
        clock_t t1 = clock();
        printf("%-8d %-14.6f\n", n, (double)(t1-t0)/CLOCKS_PER_SEC);
    }

    printf("\nVarying W (n=5 fixed):\n");
    printf("%-10s %-14s\n", "W", "Time (sec)");
    int n_fixed = 5;
    for (int i = 0; i < n_fixed; i++) { wts[i] = rand()%10+1; vals[i] = rand()%50+1; }
    int Ws[] = {10, 50, 100, 500, 1000, 5000, 10000};
    for (int k = 0; k < 7; k++) {
        int W2 = Ws[k];
        int *prev = (int *)calloc(W2+1, sizeof(int));
        int *curr = (int *)calloc(W2+1, sizeof(int));
        clock_t t0 = clock();
        for (int i = 1; i <= n_fixed; i++) {
            int wi = wts[i-1], vi = vals[i-1];
            for (int w = 0; w <= W2; w++) {
                curr[w] = prev[w];
                if (w >= wi && vi + prev[w-wi] > curr[w]) curr[w] = vi + prev[w-wi];
            }
            int *tmp = prev; prev = curr; curr = tmp;
        }
        clock_t t1 = clock();
        printf("%-10d %-14.6f\n", W2, (double)(t1-t0)/CLOCKS_PER_SEC);
        free(prev); free(curr);
    }
    printf("\nObservation: Runtime is O(nW). Both parameters cause linear growth.\n");
    printf("Large W has a greater per-unit impact because it widens the inner loop.\n");
}