#include<iostream>
#include<vector>

int main() {
  const int n = 10000;
  int tmp, sum = 0;
  std::vector<int> d = {0};
  for (int i = 1; i < n; i++) {
    tmp = 0;
    for (int p = 1; (p * p) <= i; p++)
      if (i % p == 0)
        tmp += p + ((p > 1) * (i / p != p) * (i / p)) ;
    d.push_back(tmp);
  }

  for (int a = 1; a < n - 1; a++)
    for (int b = a + 1; b < n; b++)
      sum += (a != b) * (d[a] == b) * (d[b] == a) * (a + b);

  std::cout << sum << std::endl;
  return 0;
}
