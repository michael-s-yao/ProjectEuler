#include<cmath>
#include<iostream>
#include<set>
#include<vector>

std::vector<int> list_primes(int maxn) {
  std::vector<int> primes;
  primes.push_back(2);
  bool fail;
  for (int n = 3; n <= maxn; n += 2) {
    fail = false;
    for (int i = 2; i * i <= n; i++) {
      if (n % i == 0) {
        fail = true;
        break;
      }
    }
    if (!fail)
      primes.push_back(n);
  }
  return primes;
}

int main() {
  const int maxn = 50000000;
  const int maxx = static_cast<int>(std::sqrt(maxn)) + 1;
  const std::vector<int> primes = list_primes(maxx);

  std::vector<int> p2, p3, p4;
  bool b3 = true, b4 = true;
  for (const int& p : primes) {
    if (p * p < maxn)
      p2.push_back(p * p);
    if (b3 && (p * p * p < maxn))
      p3.push_back(p * p * p);
    if (b4 && (p * p * p * p < maxn))
      p4.push_back(p * p * p * p);

    if (b4 && (p * p * p * p >= maxn))
      b4 = false;
    if (b3 && (p * p * p >= maxn))
      b3 = false;
  }

  std::set<int> nums;
  int sum;
  for (const int& a : p4) {
    for (const int& b : p3) {
      if ((sum = a + b) >= maxn)
        break;
      for (const int& c : p2) {
        if (sum + c >= maxn)
          break;
        nums.insert(sum + c);
      }
    }
  }

  std::cout << nums.size() << std::endl;
}
