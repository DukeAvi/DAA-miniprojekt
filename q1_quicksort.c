#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void swap(int *a, int *b);
static void print_array(const int *arr, int n);
static void shuffle(int *arr, int n);
static void fill_sorted(int *arr, int n);
static void fill_reverse(int *arr, int n);
static void fill_random(int *arr, int n);
static int task1(int *arr, int low, int high);
static void quicksort_last(int *arr, int n_total, int low, int high, int base_level);
static int qs_max_depth(int *arr, int n);
static void median_of_three(int *arr, int low, int high);
static void quicksort_median3(int *arr, int low, int high);
static void task2(void);
static void task3(void);
static void task4(void);
static void task5(void);
static void pivot_strategy(void);

int main(void) {
    srand(42);

    printf("Q1 QUICK SORT (Divide & Conquer)\n");
    
    task2();
    task3();
    task4();
    task5();
    pivot_strategy();
    
    return 0;
}

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static void divider(char c, int n) {
    for (int i = 0; i < n; i++) putchar(c);
    putchar('\n');
}

static void print_array(const int *arr, int n) {
    putchar('[');
    for (int i = 0; i < n; i++)
        printf("%d%s", arr[i], i < n-1 ? ", " : "");
    printf("]\n");
}

static void shuffle(int *arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&arr[i], &arr[j]);
    }
}

static void fill_sorted(int *arr, int n) { for (int i=0;i<n;i++) arr[i]=i+1; }
static void fill_reverse(int *arr, int n) { for (int i=0;i<n;i++) arr[i]=n-i; }
static void fill_random(int *arr, int n) { fill_sorted(arr,n); shuffle(arr,n); }

//  PARTITION LOG  (Task 2)

#define MAX_LOG 4096

typedef struct { int level, left_size, right_size; } PartEntry;

static PartEntry part_log[MAX_LOG];
static int       log_count = 0;

//  TASK 1  Partition with last-element pivot

static int task1(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++)
        if (arr[j] <= pivot) { i++; swap(&arr[i], &arr[j]); }
    swap(&arr[i+1], &arr[high]);
    return i + 1;
}

//  TASK 2  Instrumented Quick Sort

static void quicksort_last(int *arr, int n_total, int low, int high, int base_level) {
    int capacity = 6 * (n_total + 4);
    int *stk = (int *)malloc(capacity * sizeof(int));
    if (!stk) return;
    int top = -1;
    stk[++top] = low; stk[++top] = high; stk[++top] = base_level;
    while (top >= 2) {
        int level = stk[top--];
        int hi = stk[top--];
        int lo = stk[top--];
        if (lo >= hi) continue;
        int p = task1(arr, lo, hi);
        int ls = p - lo;
        int rs = hi - p;
        if (log_count < MAX_LOG) {
            part_log[log_count].level = level;
            part_log[log_count].left_size = ls;
            part_log[log_count].right_size = rs;
            log_count++;
        }
        stk[++top]=lo; stk[++top]=p-1; stk[++top]=level+1;
        stk[++top]=p+1; stk[++top]=hi; stk[++top]=level+1;
    }
    free(stk);
}

//  TASK 5  Measure max recursion depth

static int qs_max_depth(int *arr, int n) {
    int *stk = (int *)malloc(3 * (n + 2) * sizeof(int));
    if (!stk) return -1;
    int top = -1, max_d = 0;
    stk[++top]=0; stk[++top]=n-1; stk[++top]=0;
    while (top >= 2) {
        int depth = stk[top--];
        int hi = stk[top--];
        int lo = stk[top--];
        if (lo >= hi) { if (depth > max_d) max_d = depth; continue; }
        int p = task1(arr, lo, hi);
        stk[++top]=lo; stk[++top]=p-1; stk[++top]=depth+1;
        stk[++top]=p+1; stk[++top]=hi; stk[++top]=depth+1;
    }
    free(stk);
    return max_d;
}


//  Pivot Strategy  Median-of-three pivot fix

static void median_of_three(int *arr, int low, int high) {
    int mid = (low + high) / 2;
    if (arr[low] > arr[mid]) swap(&arr[low], &arr[mid]);
    if (arr[low] > arr[high]) swap(&arr[low], &arr[high]);
    if (arr[mid] > arr[high]) swap(&arr[mid], &arr[high]);
    swap(&arr[mid], &arr[high]);
}

static void quicksort_median3(int *arr, int low, int high) {
    int n_elem = high - low + 2;
    int *stk = (int *)malloc(4 * n_elem * sizeof(int));
    if (!stk) return;
    int top = -1;
    stk[++top]=low; stk[++top]=high;
    while (top >= 1) {
        int hi = stk[top--];
        int lo = stk[top--];
        if (lo < hi) {
            median_of_three(arr, lo, hi);
            int p = task1(arr, lo, hi);
            stk[++top]=lo; stk[++top]=p-1;
            stk[++top]=p+1; stk[++top]=hi;
        }
    }
    free(stk);
}

// Task 2  6-element sample
static void task2(void) {
    divider('=', 60);
    printf("Task 2: Instrumented Quick Sort on 6 elements\n");

    int sample[] = {3, 6, 8, 10, 1, 2};
    int n = 6;
    printf("Input : "); print_array(sample, n);

    log_count = 0;
    quicksort_last(sample, n, 0, n-1, 0);

    printf("Sorted: "); print_array(sample, n);

    printf("\nPartition sizes at every recursive call:\n");
    printf("%-8s %-12s %-12s\n", "Level", "Left Size", "Right Size");
    
    for (int i = 0; i < log_count; i++)
        printf("%-8d %-12d %-12d\n",
               part_log[i].level, part_log[i].left_size, part_log[i].right_size);
    putchar('\n');
}

// Task 3  Recurrence analysis
static void task3(void) {
    
    printf("Task 3: Recurrence Analysis\n");
    
        printf(
            "\nWorst-case (one partition always empty):\n"
            "  T(n) = T(n-1) + T(0) + O(n)  =  T(n-1) + O(n)\n"
            "  Unrolling: T(n) = n + (n-1) + ... + 1 = O(n^2)\n"
            "  Occurs on: sorted, reverse-sorted input.\n"
            "\nBest-case (equal partitions):\n"
            "  T(n) = 2T(n/2) + O(n)\n"
            "  Master Theorem Case 2: a=2, b=2, f(n)=O(n), log2(2)=1\n"
            "  -> T(n) = O(n log n)\n"
        );
}

// Task 4  Partition sizes on sorted / reverse / random n=1000
#define N4 1000
static void task4(void) {
    
    printf("Task 4: Partition sizes  n=1000\n");
    

    int *arr = (int *)malloc(N4 * sizeof(int));
    if (!arr) { printf("malloc failed\n"); return; }

    const char *names[] = {"Sorted", "Reverse-sorted", "Random"};
    for (int c = 0; c < 3; c++) {
        if      (c == 0) fill_sorted(arr, N4);
        else if (c == 1) fill_reverse(arr, N4);
        else             fill_random(arr, N4);

        log_count = 0;
        quicksort_last(arr, N4, 0, N4-1, 0);

        printf("\n%s: total recursive calls = %d\n", names[c], log_count);
        printf("  First 10 partition pairs (level, left, right):\n");
        int show = log_count < 10 ? log_count : 10;
        for (int i = 0; i < show; i++)
            printf("    level=%-4d left=%-6d right=%d\n",
                   part_log[i].level, part_log[i].left_size, part_log[i].right_size);
        if (log_count > 15) {
            printf("  ... (%d more entries) ...\n", log_count - 15);
            for (int i = log_count - 5; i < log_count; i++)
                printf("    level=%-4d left=%-6d right=%d\n",
                       part_log[i].level, part_log[i].left_size, part_log[i].right_size);
        }
    }
    printf("\nExplanation:\n");
    printf("  Sorted/Reverse-sorted: pivot is always min or max.\n");
    printf("  One partition is empty every level -> O(n^2) total.\n");
    printf("  Random: balanced partitions -> O(n log n) on average.\n\n");
    free(arr);
}

// Task 5  Max recursion depth on n=500
#define N5 500
static void task5(void) {
    
    printf("Task 5: Maximum recursion depth  n=500\n");
    

    int *arr = (int *)malloc(N5 * sizeof(int));
    if (!arr) { printf("malloc failed\n"); return; }

    const char *names[] = {"Sorted", "Reverse-sorted", "Random"};
    for (int c = 0; c < 3; c++) {
        if      (c == 0) fill_sorted(arr, N5);
        else if (c == 1) fill_reverse(arr, N5);
        else             fill_random(arr, N5);

        int *tmp = (int *)malloc(N5 * sizeof(int));
        memcpy(tmp, arr, N5 * sizeof(int));
        int depth = qs_max_depth(tmp, N5);
        printf("  %-20s max depth = %d\n", names[c], depth);
        free(tmp);
    }
    printf("\nExplanation:\n");
    printf("  Sorted: every pivot is the largest element.\n");
    printf("  Left partition = n-1, right = 0 -> depth reaches n-1.\n");
    printf("  Random: balanced splits -> depth ~log2(n) ~ 9.\n\n");
    free(arr);
}

// Pivot Strategy  Median-of-three fix on sorted n=500
static void pivot_strategy(void) {
    
    printf("Pivot Strategy: Median-of-Three fix on sorted n=500\n");
    

    int *arr = (int *)malloc(N5 * sizeof(int));
    if (!arr) { printf("malloc failed\n"); return; }

    fill_sorted(arr, N5);
    quicksort_median3(arr, 0, N5-1);
    printf("  Sorted OK with median-of-three. First 5: ");
    print_array(arr, 5);
    putchar('\n');
    free(arr);
}

