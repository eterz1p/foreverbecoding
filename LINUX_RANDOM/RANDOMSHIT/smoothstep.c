#include <stdio.h>
#include <math.h>

double binomial_coefficient(int n, int k) {
    if (k > n || k < 0) return 0.0;
    if (k == 0 || k == n) return 1.0;
    
    if (k > n - k) {
        k = n - k;
    }
    
    double result = 1.0;
    for (int i = 0; i < k; i++) {
        result *= (n - i);
        result /= (i + 1);
    }
    
    return result;
}

// Clamp function
double clamp(double x, double min_val, double max_val) {
    if (x < min_val) return min_val;
    if (x > max_val) return max_val;
    return x;
}

// Generalized smoothstep function
double smoothstep(double x, double x_min, double x_max, int N) {
    // Normalize and clamp x to [0, 1]
    x = clamp((x - x_min) / (x_max - x_min), 0.0, 1.0);
    
    double result = 0.0;
    
    // Sum over n from 0 to N
    for (int n = 0; n <= N; n++) {
        double term = binomial_coefficient(N + n, n) * 
                      binomial_coefficient(2 * N + 1, N - n) * 
                      pow(-x, n);
        result += term;
    }
    
    // Multiply by x^(N+1)
    result *= pow(x, N + 1);
    
    return result;
}

// Example usage
int main() {
    printf("Generalized Smoothstep Examples:\n\n");
    
    // Test with different N values
    for (int N = 1; N <= 5; N++) {
        printf("N = %d:\n", N);
        for (double x = 0.0; x <= 1.0; x += 0.2) {
            printf("  smoothstep(%.1f) = %.6f\n", x, smoothstep(x, 0.0, 1.0, N));
        }
        printf("\n");
    }
    
    // Classic smoothstep (N=1) matches the standard 3t² - 2t³
    printf("Classic smoothstep (N=1) at x=0.5: %.6f\n", smoothstep(0.5, 0.0, 1.0, 1));
    
    return 0;
}
