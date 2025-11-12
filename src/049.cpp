#include<iostream>
#include<string>
#include<set>
#include<vector>

bool is_prime(int n) {
  if (n <= 1)
    return false;
  for (int p = 2; p * p <= n; p++)
    if (n % p == 0)
      return false;
  return true;
}

bool check(int n, const int& dn, std::vector<bool>& primes) {
  if (n + (2 * dn) >= static_cast<int>(primes.size()))
    return false;

  if (!(primes[n] && primes[n + dn] && primes[n + (2 * dn)]))
    return false;
  std::string s1 = std::to_string(n);
  std::string s2 = std::to_string(n + dn);
  std::string s3 = std::to_string(n + (2 * dn));
  std::set<char> u1(s1.begin(), s1.end());
  std::set<char> u2(s2.begin(), s2.end());
  std::set<char> u3(s3.begin(), s3.end());
  bool result;
  if ((result = (u1 == u2 && u1 == u3)))
    std::cout << s1 << s2 << s3 << std::endl;
  return result;
}

int main() {
  const int maxn = 10000, dn = 3330;
  std::vector<bool> primes;
  for (int n = 0; n <= maxn; n++)
    primes.push_back(is_prime(n));

  for (int n = maxn - (2 * dn) - 1; n >= 0; n--)
    if (check(n, dn, primes))
      break;
  return 0;
}
