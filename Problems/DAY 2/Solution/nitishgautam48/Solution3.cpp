#include <stdio.h>
#include <stdlib.h>

// Approach: Binary search the final answer x from 1 to 2n. For a given x, count
//           how many elements at each index are >= x (0, 1, or 2). Any group of
//           non-2 indices that has at least one 0 collapses down to a single 0
//           and cancels out one 2, so x works if we have more 2s than such groups.
// Time Complexity: O(n log n) per test case
// Space Complexity: O(1) extra space beyond the input arrays

int can(int x, int n, int *a, int *b) {
    if (n == 1) {
        return a[0] >= x && b[0] >= x;
    }

    int twos = 0, bad = 0, has_zero = 0;
    for (int i = 0; i < n; i++) {
        int c = (a[i] >= x) + (b[i] >= x);
        if (c == 2) {
            twos++;
            if (has_zero) {
                bad++;
                has_zero = 0;
            }
        } else if (c == 0) {
            has_zero = 1;
        }
    }
    if (has_zero) bad++;

    return twos > bad;
}

void solve() {
    int n;
    if (scanf("%d", &n) != 1) return;

    int *a = (int *)malloc(n * sizeof(int));
    int *b = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);

    int lo = 1, hi = 2 * n, best = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (can(mid, n, a, b)) {
            best = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    printf("%d\n", best);
    free(a);
    free(b);
}

int main() {
    int t;
    if (scanf("%d", &t) == 1) {
        while (t--) solve();
    }
    return 0;
}
