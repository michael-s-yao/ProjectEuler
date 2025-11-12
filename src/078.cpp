#include<iostream>
#include<vector>

int main() {
  const int mod = 1000000;
  std::vector<int> p = {1};

  int n = 0, total, k, x, y, s;
  while (++n) {
    total = 0, k = 0;
    while (++k) {
      if ((x = (k * (3 * k - 1)) / 2) > n)
        break;
      s = (k % 2 == 1) ? 1 : -1;
      total += s * p[n - x];

      if ((y = k * (3 * k + 1) / 2) > n)
        continue;
      total += s * p[n - y];
    }

    p.push_back((total % mod + mod) % mod);

    if (p[n] == 0)
      break;
  }
  std::cout << n << std::endl;
  return 0;
}
