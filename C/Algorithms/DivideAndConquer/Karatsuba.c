#include <stdio.h>
#include <math.h>

int numDigits(long long n) {
  int count = 0;
  if (n == 0) {
    return 1;
  }
  while (n > 0) {
    count++;
    n /= 10;
  }
  return count;
}

long long karatsuba(long long x, long long y) {
  if (x < 10 || y < 10) {
    return x * y;
  }

  int n = numDigits(x) > numDigits(y) ? numDigits(x) : numDigits(y);
  int half = n / 2;
  long long power = (long long)pow(10, half);

  long long high1 = x / power, low1 = x % power;
  long long high2 = y / power, low2 = y % power;

  long long z0 = karatsuba(low1, low2);
  long long z1 = karatsuba(low1 + high1, low2 + high2);
  long long z2 = karatsuba(high1, high2);

  return z2 * (long long)pow(10, 2 * half) + (z1 - z2 - z0) * power + z0;
}

int main() {
  long long x = 1234;
  long long y = 5678;

  printf("Product: %lld\n", karatsuba(x, y));

  return 0;
}
