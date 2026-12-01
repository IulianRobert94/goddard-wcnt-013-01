# Goddard triplets exist (WCNT 013.01)

**Iulian Robert Andrei**, Independent researcher, Bucharest, Romania · 1 December 2026

## Question

Bart Goddard, West Coast Number Theory, December 2013, problem 013.01. Let D(n) = #{k ≤ n : σ(k) < 2k}. Call n a *Goddard number* if σ(n) < 2n and σ(D(n)) > 2D(n). *Do there exist Goddard triplets (n, n+1, n+2 all Goddard)? Quadruplets? Quintuplets?* Goddard and Luca proved that there are infinitely many Goddard twins and no sextuplets. [Problem list](https://westcoastnumbertheory.org/wp-content/uploads/2014/12/wcnt-problem-2013.pdf) · [Goddard–Luca, Houston J. Math. 42 (2016)](https://www.math.uh.edu/~hjm/Vol42-4.html)

We use the definition of the problem list, in which n itself must be deficient.

## Answer: triplets exist

**227378971, 227378972, 227378973** are Goddard numbers. All three are deficient, and

D = 171078830, 171078831, 171078832

are abundant. Below 4.5·10⁸ there are exactly three triplets, ending at 227378973, 356206319 and 446629845. There is no quadruplet below 4.5·10⁸.

## Why the triplets appear where they do

If n, n+1 and n+2 are all deficient, then D(n), D(n)+1 and D(n)+2 are consecutive integers. A triplet therefore needs three consecutive abundant numbers. The smallest such run starts at 171078830 (OEIS [A094268](https://oeis.org/A094268)), and the first Goddard triplet sits exactly on it. A quadruplet would need four consecutive abundant numbers. The smallest such run is not known; OEIS records only an upper bound of about 1.4·10³⁸. So a direct search cannot settle quadruplets.

## Verification

Two independent programs agree on every triplet:

- `direct_sieve.c` computes σ(n) for all n ≤ X by a plain divisor sieve. `direct-450M.log` comes from `./direct_sieve 450000000`.
- `segmented_sieve.c` computes σ segment by segment with divisor pairs and keeps a bitset of abundant numbers. `segmented-450M.log` comes from `./segmented_sieve 450000000`.

Build with `cc -O3 direct_sieve.c -o direct_sieve` and `cc -O3 segmented_sieve.c -o segmented_sieve -lm`. The σ conditions for the first triplet were also checked separately with PARI/GP's `sigma`. A Lean proof is not included, since it would have to count every deficient number up to 2.27·10⁸ inside the kernel.

## Credit

Iulian Robert Andrei. Claude (Anthropic) assisted with the search and the verification.
