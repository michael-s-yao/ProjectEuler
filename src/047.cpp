#include<iostream>
#include<map>
#include<vector>

bool is_prime(int n) {
  if (n <= 1)
    return false;

  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

std::map<int, size_t> prime_factorization(int n) {
  std::map<int, size_t> factors;
  for (int i = 2; i <= n; i++) {
    while (n % i == 0) {
      if (factors.find(i) == factors.end())
        factors[i] = 1;
      else
        factors[i]++;
      n /= i;
    }
  }
  return factors;
}

bool distinct_factors(std::map<int, size_t> a, std::map<int, size_t> b) {
  for (const auto &pa : a)
    if (b.find(pa.first) != b.end() && b[pa.first] == pa.second)
      return false;

  for (const auto &pb : b)
    if (a.find(pb.first) != a.end() && a[pb.first] == pb.second)
      return false;

  return true;
}

int main() {
  std::vector<int> k = {2, 3, 4, 5};
  std::vector<std::map<int, size_t>> f;
  bool valid;
  for (const int &pk : k)
    f.push_back(prime_factorization(pk));

  while ((valid = true)) {
    for (const std::map<int, size_t> &pf : f)
      if (pf.size() != k.size()) {
        k.erase(k.begin()), f.erase(f.begin());
        k.push_back(k[k.size() - 1] + 1);
        f.push_back(prime_factorization(k[k.size() - 1]));
        valid = false;
        break;
      }
    if (!valid)
      continue;

    for (size_t i = 0; i + 1 < f.size(); i++) {
      for (size_t j = i + 1; j < f.size(); j++) {
        if (i == j)
          valid = false;
        if (!(distinct_factors(f[i], f[j]))) {
          k.erase(k.begin()), f.erase(f.begin());
          k.push_back(k[k.size() - 1] + 1);
          f.push_back(prime_factorization(k[k.size() - 1]));
          valid = false;
        }
        if (!valid)
          break;
      }

      if (!valid)
        break;
    }

    if (valid)
      break;
  }
  std::cout << k[0] << std::endl;
  return 0;
}
