#include<iostream>
#include<set>

bool is_prime(int n) {
  if (n <= 1)
    return false;
  for (int p = 2; p * p <= n; p++)
    if (n % p == 0)
      return false;
  return true;
}

bool is_square(int n) {
  int p = 1;
  while (p * p < n)
    p++;
  return (p * p == n);
}

int main() {
  std::set<int> primes;
  primes.emplace(2);
  int n = 3;
  bool f;
  while (true) {
    if (is_prime(n))
      primes.emplace(n);
    else {
      f = false;
      for (int p : primes) {
        if (is_square((n - p) / 2)) {
          f = true;
          break;
        }
      }
      if (!f)
        break;
    }
    n += 2;
  }
  std::cout << n << std::endl;
}
