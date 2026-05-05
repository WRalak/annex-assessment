#include <stdio.h>
#include <math.h>

long pthFactor(long n, long p) {
    long count = 0;
    long sqrt_n = (long)sqrt(n);
    
    // First pass: find factors up to sqrt(n)
    for (long i = 1; i <= sqrt_n; i++) {
        if (n % i == 0) {
            count++;
            if (count == p) {
                return i;
            }
        }
    }
    
    // Second pass: find paired factors (larger ones)
    // We need to check from sqrt_n down to 1
    for (long i = sqrt_n; i >= 1; i--) {
        if (n % i == 0) {
            long paired = n / i;
            // Skip if it's the same as i (perfect square)
            if (paired != i) {
                count++;
                if (count == p) {
                    return paired;
                }
            }
        }
    }
    
    return 0;
}

// Test with example
int main() {
    printf("%ld\n", pthFactor(10, 3));  // Output: 5
    printf("%ld\n", pthFactor(16, 5));  // Output: 16 (factors: 1,2,4,8,16)
    printf("%ld\n", pthFactor(7, 2));   // Output: 7 (factors: 1,7)
    printf("%ld\n", pthFactor(4, 4));   // Output: 0 (only 3 factors)
    return 0;
}