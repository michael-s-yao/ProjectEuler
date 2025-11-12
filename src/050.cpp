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
  const int n = 1000000;

  std::vector<int> ps = {2};
  for (int i = 3; i <= n; i += 2)
    if (is_prime(i))
      ps.push_back(i);

  std::vector<bool> isp;
  for (int i = 0; i <= n; i++)
    isp.push_back(is_prime(i));

  int best_prime;
  size_t end;
  uint64_t tmp, best_len = 0;
  for (size_t start = 0; start < ps.size() - 1; start++) {
    tmp = ps[start];
    for (end = start + 1; end < ps.size(); end++)
      tmp += ps[end];
    while (tmp > n || !(isp[tmp]))
      tmp -= ps[--end];
    if (end - start > best_len)
      best_prime = tmp, best_len = end - start;
  }

  std::cout << best_prime << std::endl;
  return 0;
}
