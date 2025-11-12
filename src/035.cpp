#include<iostream>
#include<map>
#include<string>

void rotate(std::string &n) {
  if (n.size() <= 1)
    return;
  n = n.substr(1) + std::to_string(n[0] - '0');
}

bool is_prime(int n, std::map<int, bool> &mem) {
  if (mem.find(n) != mem.end())
    return mem[n];
  if (n < 2)
    return false;
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

bool is_circular(int n, std::map<int, bool> &mem) {
  if (!is_prime(n, mem))
    return false;
  std::string s = std::to_string(n);
  rotate(s);
  while (std::stoi(s) != n) {
    if (!is_prime(std::stoi(s), mem))
      return false;
    rotate(s);
  }
  return true;
}

int main() {
  int total = 1;
  std::map<int, bool> mem;
  for (int p = 3; p < 1000000; p += 2)
    total += is_circular(p, mem);
  std::cout << total << std::endl;
  return 0;
}
