// Independent check of Goddard triplets (WCNT 013.01): n Goddard iff sigma(n) < 2n and sigma(D(n)) > 2 D(n),
// D(n) = #{k <= n : sigma(k) < 2k}.  Plain sigma sieve up to X (uint64 array), then direct scan.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc, char **argv) {
    uint64_t X = strtoull(argv[1], 0, 10);
    uint64_t *s = calloc(X + 1, sizeof(uint64_t));
    for (uint64_t d = 1; d <= X; d++) for (uint64_t m = d; m <= X; m += d) s[m] += d;
    uint64_t D = 0, run = 0; long runs[8] = {0};
    for (uint64_t n = 1; n <= X; n++) {
        int def = s[n] < 2 * n;
        if (def) D++;
        int g = def && D >= 1 && s[D] > 2 * D;
        if (g) run++; else { if (run >= 3) printf("run of %llu ending at %llu (D at the last term = %llu)\n", (unsigned long long)run, (unsigned long long)(n - 1), (unsigned long long)(D - (def ? 1 : 0))); if (run < 8) runs[run]++; run = 0; }
    }
    fprintf(stderr, "X=%llu runs: 1:%ld 2:%ld 3:%ld 4:%ld\n", (unsigned long long)X, runs[1], runs[2], runs[3], runs[4]);
    return 0;
}
