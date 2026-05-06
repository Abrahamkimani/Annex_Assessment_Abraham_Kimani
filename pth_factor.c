#include <stdio.h>

long pthFactor(long n, long p) {
    long factorCount = 0;
    long sqrtN = 1;

/*finding the square root first of the number */
    for (long d = 1; d <= n / d; ++d) {
        sqrtN = d;
        if (n % d == 0) {
            ++factorCount;
            if (factorCount == p) {
                return d;
            }
        }
    }

    long totalFactors = factorCount * 2;
    if (sqrtN * sqrtN == n) {
        totalFactors -= 1;
    }

    if (p > totalFactors) {
        return 0;
    }

    long wantFromBack = totalFactors - p + 1;
    long hitCount = 0;

    for (long d = sqrtN; d >= 1; --d) {
        if (n % d == 0) {
            ++hitCount;
            if (hitCount == wantFromBack) {
                return n / d;
            }
        }
    }

    return 0;
}
