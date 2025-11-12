#include<iostream>
#include<set>

bool is_prime(int n) {
  if (n <= 1)
    return false;
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false; 
  return true;
}

size_t count(int a, int b, std::set<int> &primes) {
  int n = 0, p;
  size_t total = 0;
  while (true) {
    p = (n * n) + (a * n) + b;
    if (primes.find(p) != primes.end())
      total++;
    else if (!is_prime(p))
      break;
    else {
      total++;
      primes.emplace(p);
    }
    n++;
  }
  return total;
}

int main() {
  std::set<int> primes;
  int n = 1000, best_prod;
  size_t best_n = 0, tmp;
  for (int a = -n + 1; a <= n - 1; a++)
    for (int b = -n; b <= n; b++)
      if ((tmp = count(a, b, primes)) > best_n)
        best_n = tmp, best_prod = a * b;
  std::cout << best_prod << std::endl;
  return 0;
}
