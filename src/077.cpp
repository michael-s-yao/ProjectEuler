#include<iostream>
#include<vector>

bool is_prime(int n) {
  if (n < 2)
    return false;
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

int main() {
  const int targ = 5000, maxn = 10000;

  std::vector<int> primes = {2};
  for (int p = 3; p < maxn; p += 2)
    if (is_prime(p))
      primes.push_back(p);

  std::vector<int> dp(maxn + 1, 0);
  dp[0] = 1;

  for (const int& p : primes)
    for (int s = p; s <= maxn; s++)
      dp[s] += dp[s - p];

  int n = 2;
  while (n <= maxn && dp[n] <= targ)
    n++;
  std::cout << n << std::endl;
  return 0;
}
