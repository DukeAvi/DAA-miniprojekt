#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHA_SIZE 256

typedef struct {
    int  shift[ALPHA_SIZE];
    int  m;
    char pattern[256];
} ShiftTable;

static void build_shift_table(ShiftTable *st, const char *pattern);
static int horspool_search(const ShiftTable *st, const char *text, int *match_positions, int *comparisons, int verbose);
static int naive_search(const char *text, const char *pattern, int *comparisons);
static void demo_task1(void);
static void demo_task2(void);
static void demo_task3(void);
static void demo_task4(void);
static void demo_task5(void);

int main(void) {
    srand(42);

    printf("  HORSPOOL'S STRING MATCHING\n\n");

    demo_task1();
    demo_task2();
    demo_task3();
    demo_task4();
    demo_task5();
    return 0;
}

// Task 1 & 3: Shift table construction as a separate function
static void build_shift_table(ShiftTable *st, const char *pattern) {
    st->m = (int)strlen(pattern);
    strncpy(st->pattern, pattern, 255);
    st->pattern[255] = '\0';

    for (int c = 0; c < ALPHA_SIZE; c++) st->shift[c] = st->m;

    for (int i = 0; i < st->m - 1; i++)
        st->shift[(unsigned char)pattern[i]] = st->m - 1 - i;
}

// Task 2 & 3: Matching scan as a separate function, with alignment tracing
static int horspool_search(const ShiftTable *st,
                           const char *text,
                           int *match_positions,
                           int *comparisons,
                           int verbose) {
    int n       = (int)strlen(text);
    int m       = st->m;
    int matches = 0;
    *comparisons = 0;

    if (verbose) {
        printf("\n  Text   : %s\n", text);
        printf("  Pattern: %s  (m=%d)\n", st->pattern, m);
        printf("  %-6s %-10s %-8s %s\n", "k", "text[k]", "shift", "action");
    }

    int k = m - 1;
    while (k < n) {
        unsigned char c = (unsigned char)text[k];
        int s           = st->shift[c];
        (*comparisons)++;

        if (verbose) printf("  %-6d %-10c %-8d", k, (char)c, s);

        if (text[k] == st->pattern[m-1]) {
            int j = m - 2, i = k - 1;
            while (j >= 0 && i >= 0 && text[i] == st->pattern[j]) {
                (*comparisons)++; j--; i--;
            }
            if (j < 0) {
                int start = k - m + 1;
                match_positions[matches++] = start;
                if (verbose) printf("MATCH at position %d\n", start);
            } else {
                (*comparisons)++;
                if (verbose) printf("partial match, mismatch\n");
            }
        } else {
            if (verbose) printf("no match, shift by %d\n", s);
        }

        k += s;
    }
    return matches;
}

// Task 5: Naive left-to-right scan baseline
static int naive_search(const char *text, const char *pattern, int *comparisons) {
    int n = (int)strlen(text);
    int m = (int)strlen(pattern);
    int matches = 0;
    *comparisons = 0;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m) {
            (*comparisons)++;
            if (text[i+j] != pattern[j]) break;
            j++;
        }
        if (j == m) matches++;
    }
    return matches;
}

// Task 1: Construct table, show entries, and explain values for absent characters
static void demo_task1(void) {
    printf("Task 1: Shift Table Construction\n\n");

    ShiftTable st;
    build_shift_table(&st, "BARBER");

    printf("Pattern P = '%s'  (m=%d)\n", st.pattern, st.m);
    printf("\nShift table (chars that appear in pattern):\n");
    printf("%-8s %-8s\n", "Char", "Shift");

    int seen[ALPHA_SIZE] = {0};
    for (int i = 0; i < st.m; i++) {
        unsigned char c = (unsigned char)st.pattern[i];
        if (!seen[c]) { printf("  %-6c %-8d\n", (char)c, st.shift[c]); seen[c]=1; }
    }
    printf("\nAny other character -> shift = %d (= m)\n", st.m);
    printf("Rationale: absent char cannot participate in a match;\n");
    printf("shift entire window past current alignment.\n\n");
}

// Task 2: Concrete alignment trace 
static void demo_task2(void) {
    printf("Task 2: Full Alignment Trace\n\n");

    ShiftTable st;
    build_shift_table(&st, "BARBER");

    const char *text = "JIM_SAW_ME_IN_A_BARBERSHOP";
    int positions[64], comps;
    int cnt = horspool_search(&st, text, positions, &comps, 1);

    printf("\n  Matches found at: ");
    for (int i = 0; i < cnt; i++) printf("%d ", positions[i]);
    printf("\n  Total comparisons: %d\n\n", comps);
}

// Task 3: Preprocess once, apply to three different texts
static void demo_task3(void) {
    printf("Task 3: One Preprocessing, Three Scans\n\n");

    ShiftTable st;
    build_shift_table(&st, "NEEDLE");

    printf("Pattern '%s' preprocessed once.\n", st.pattern);
    printf("Shift table entries (chars in pattern):\n");
    for (int c = 0; c < ALPHA_SIZE; c++)
        if (st.shift[c] != st.m)
            printf("  '%c' -> %d\n", (char)c, st.shift[c]);

    const char *texts[] = {
        "FIND_THE_NEEDLE_IN_THE_HAYSTACK",
        "NO_MATCH_HERE_AT_ALL",
        "NEEDLE_AT_START_AND_NEEDLE_AGAIN",
    };

    for (int t = 0; t < 3; t++) {
        int positions[64], comps;
        int cnt = horspool_search(&st, texts[t], positions, &comps, 0);
        printf("\n  Text   : %s\n", texts[t]);
        printf("  Matches: ");
        if (cnt == 0) printf("none\n");
        else { for (int i=0;i<cnt;i++) printf("%d ",positions[i]); putchar('\n'); }
        printf("  Comparisons: %d\n", comps);
    }
    putchar('\n');
}

// Task 4: Time complexity, worst-case construction, and verification
static void demo_task4(void) {
    printf("Task 4: Complexity & Worst-Case Construction\n");

    printf(
      "\nBest case : O(n/m) – every alignment shifts by m (char absent).\n"
      "Worst case: O(nm)  – shift=1 every alignment, m comparisons each.\n"
      "\nWorst-case example:\n"
      "  Pattern P = \"BAAA\"  (m=4)\n"
      "  shift['A'] = m-1-2 = 1  (rightmost A before last is at idx 2)\n"
      "  Text T = \"AAAA...A\"  (all A's, no match)\n"
      "  Each alignment: compare 4 chars, fails on 'B', shift by 1.\n"
      "  -> (n-m+1) * m comparisons = O(nm).\n"
    );

    ShiftTable st;
    build_shift_table(&st, "BAAA");

    int n = 20;
    char text[21];
    memset(text, 'A', n); text[n] = '\0';

    printf("  Pattern: %s\n", st.pattern);
    printf("  Text   : %s\n", text);

    int positions[64], comps;
    int cnt = horspool_search(&st, text, positions, &comps, 0);

    printf("  Actual comparisons   : %d\n", comps);
    printf("  Theoretical upper bnd: %d  (= (n-m+1)*m = %d*%d)\n",
           (n - st.m + 1) * st.m, n - st.m + 1, st.m);
    printf("  Matches: %d\n\n", cnt);
}

// Task 5: Varying text length, tabular comparison, and trend discussion
static void demo_task5(void) {
    printf("Task 5: Horspool vs Naive – varying text length\n\n");

    const char *pattern = "ALGORITHM";
    ShiftTable st;
    build_shift_table(&st, pattern);

    printf("Pattern: '%s'  (m=%d)\n\n", pattern, st.m);
    printf("%-10s %-18s %-16s %-12s\n",
           "n", "Horspool comps", "Naive comps", "Ratio(N/H)");

    const char alpha[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ ";
    int alpha_len = (int)strlen(alpha);

    int ns[] = {1000, 5000, 10000, 50000, 100000};
    for (int k = 0; k < 5; k++) {
        int n = ns[k];
        char *text = (char *)malloc(n + 1);
        if (!text) break;
        for (int i = 0; i < n; i++) text[i] = alpha[rand() % alpha_len];
        text[n] = '\0';

        int pos[1024], h_comps, n_comps;
        horspool_search(&st, text, pos, &h_comps, 0);
        naive_search(text, pattern, &n_comps);

        double ratio = h_comps > 0 ? (double)n_comps / h_comps : 0.0;
        printf("%-10d %-18d %-16d %.2fx\n", n, h_comps, n_comps, ratio);
        free(text);
    }

    printf("\nTrend:\n");
    printf("  Horspool makes far fewer comparisons than naive.\n");
    printf("  Ratio stabilises near m/avg_shift (~7-8x for this pattern).\n");
    printf("  Confirms sub-linear best-case behaviour on typical input.\n\n");
}