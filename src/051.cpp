#include<algorithm>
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
  const int maxn = 1000000, min_family_size = 8;

  std::vector<std::string> primes = {"2"};
  for (int p = 3; p <= maxn; p++)
    if (is_prime(p))
      primes.push_back(std::to_string(p));

  std::string tmp;
  const std::string digits = "0123456789";
  int count, smallest, tmpval;
  for (const std::string& p : primes) {
    for (int mask = 1; mask < (1 << p.size()); ++mask) {
      count = 0, smallest = maxn;
      for (const char& c : digits) {
        tmp = p;
        for (size_t i = 0; i < p.size(); i++)
          if (mask & (1 << i))
            tmp[i] = c;
        if (tmp[0] == '0')
          continue;
        count += std::binary_search(primes.begin(), primes.end(), tmp);
        tmpval = std::stoi(tmp);
        smallest = (smallest > tmpval) ? tmpval : smallest;
      }
      if (count >= min_family_size) {
        std::cout << smallest << std::endl;
        return 0;
      }
    }
  }
  std::cerr << "No solution found up to " << maxn << std::endl;
  return 0;
}
