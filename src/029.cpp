#include<iostream>
#include<map>
#include<set>
#include<vector>

bool is_prime(int n) {
  if (n < 2)
    return false;
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

std::map<int, size_t> prime_factorization(int a, int b, std::vector<bool> &p_status) {
  std::map<int, size_t> factors;
  for (int i = 2; i * i <= a; i++) {
    if (!p_status[i])
      continue;
    while (a % i == 0) {
      if (factors.count(i))
        factors[i]++;
      else
        factors[i] = 1;
      a = a / i;
    }
  }
  if (p_status[a]) {
    if (factors.count(a))
      factors[a]++;
    else
      factors[a] = 1;
  }
  for (auto &pair : factors)
    pair.second *= b;
  return factors;
}

int main() {
  const int maxa = 100, maxb = 100;
  std::vector<bool> primes;
  for (int i = 0; i <= maxa; i++)
    primes.push_back(is_prime(i));

  std::set<std::map<int, size_t>> factorizations;
  for (int a = 2; a <= maxa; a++)
    for (int b = 2; b <= maxb; b++)
      factorizations.insert(prime_factorization(a, b, primes));
  std::cout << factorizations.size() << std::endl;
  return 0;
}
