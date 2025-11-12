#include<algorithm>
#include<cmath>
#include<iostream>
#include<string>
#include<vector>

bool is_prime(int& n) {
  if (n <= 1)
    return false;
  else if (n == 2)
    return true;
  else if (n % 2 == 0)
    return false;
  for (int i = 3; i * i <= n; i += 2)
    if (n % i == 0)
      return false;
  return true;
}

bool is_perm(int& a, int& b) {
  std::string sa = std::to_string(a), sb = std::to_string(b);
  if (sa.size() != sb.size())
    return false;
  std::sort(sa.begin(), sa.end()), std::sort(sb.begin(), sb.end());
  return sa == sb;
}

// If $n = \prod p_i^{k_i}$, then $n / \varphi(n) = \prod \frac{1}{1 - 1/p_i}$.
// If we want the ratio to be small, then we want $p_i$ to be large and few.
// Choose numbers with few large prime factors.
int main() {
  const int maxn = 10000000;
  std::vector<int> primes = {2};
  for (int x = 3; x <= maxn; x += 2)
    if (is_prime(x))
      primes.push_back(x);

  int n, phi, bestn;
  double best = static_cast<double>(maxn), ratio;
  for (size_t i = 0; i < primes.size() && primes[i] * primes[i] <= maxn; i++) {
    for (size_t j = i; j < primes.size(); j++) {
      if ((n = primes[i] * primes[j]) >= maxn)
        break;
      phi = (primes[i] - 1) * (primes[j] - 1);
      if (((ratio = static_cast<double>(n) / phi) < best) && is_perm(n, phi))
        best = ratio, bestn = n;
    }
  }
      
  std::cout << bestn << std::endl;
}
