#include<iostream>
#include<vector>

uint64_t gcd(uint64_t a, uint64_t b) {
  uint64_t tmp = b;
  while (b != 0) {
    tmp = b;
    b = a % b;
    a = tmp;
  }
  return a;
}

uint64_t nCr(uint64_t n, uint64_t r) {
  std::vector<uint64_t> num;
  uint64_t ll = (r > (n / 2)) ? r : n - r;
  for (uint64_t i = n; i > ll; i--)
    num.push_back(i);

  std::vector<uint64_t> den;
  ll = (ll == r) ? (n - r) : r;
  for (uint64_t i = ll; i >= 1; i--)
    den.push_back(i);

  uint64_t q;
  for (size_t i = 0; i < num.size(); i++)
    for (size_t j = 0; j < den.size(); j++)
      if ((num[i] > 1) && (den[j] > 1) && (q = gcd(num[i], den[j])))
        num[i] /= q, den[j] /= q;

  uint64_t x = 1;
  for (const uint64_t& a : num)
    x *= a;
  for (const uint64_t& b : den)
    x /= b;
  return x;
}

int main() {
  int count = 0;
  for (uint64_t n = 23; n <= 100; n++)
    for (uint64_t r = 1; r <= n; r++)
      count += (nCr(n, r) > 1000000);
  std::cout << count << std::endl;
  return 0;
}
