#include<iostream>
#include<set>

bool is_abundant(int n) {
  if (n <= 1)
    return false;
  std::set<int> factors;
  for (int i = 1; i * i <= n; i++) {
    if (n % i == 0) {
      factors.insert(i);
      factors.insert(n / i);
    }
  }
  int sum = 0;
  for (const int &f : factors)
    sum += (f < n) * f;
  return sum > n;
}

bool is_abundant_sum(int n, std::set<int> &abundant) {
  for (const int &a : abundant)
    if (a < n && abundant.find(n - a) != abundant.end())
      return true;
  return false;
}

int main() {
  const int maxn = 28123;
  std::set<int> abundant;
  for (int i = 12; i < maxn; i++)
    if (is_abundant(i))
      abundant.insert(i);

  int sum = 0;
  for (int i = 1; i < maxn; i++)  
    sum += (!is_abundant_sum(i, abundant)) * i;
  std::cout << sum << std::endl;
  return 0;
}
