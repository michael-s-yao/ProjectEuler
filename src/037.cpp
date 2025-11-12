#include<iostream>
#include<string>
#include<vector>

bool is_prime(int n) {
  if (n <= 1)
    return false;
  for (int p = 2; p * p <= n; p++)
    if (n % p == 0)
      return false;
  return true;
}

bool is_truncatable_prime(int n, std::vector<bool> &primes) {
  int tmp = n;
  while (tmp > 0) {
    if (!primes[tmp])
      return false;
    tmp /= 10;
  }

  tmp = std::stoi(std::to_string(n).substr(1));
  while (tmp >= 10) {
    if (!primes[tmp])
      return false;
    tmp = std::stoi(std::to_string(tmp).substr(1));
  }
  return primes[tmp];
}

int main() {
  const int maxn = 1000000;
  std::vector<bool> primes;

  for (int n = 0; n < maxn; n++)
    primes.push_back(is_prime(n));

  std::vector<int> truncatable;
  for (int n = 10; n < maxn; n++)
    if (is_truncatable_prime(n, primes))
      truncatable.push_back(n);

  int sum = 0;
  for (size_t i = 0; i < truncatable.size(); i++)
    sum += truncatable[i];

  if (truncatable.size() == 11)
    std::cout << sum << std::endl;
  return 0;
}
