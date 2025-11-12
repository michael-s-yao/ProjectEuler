#include<iostream>
#include<string>
#include<vector>

std::string n(int n) {
  std::string s = ".";
  for (int i = 0; i < n; i++)
    s.append(std::to_string(i + 1));
  return s;
}

int main() {
  std::string num = n(1000000);
  int prod = 1;
  const std::vector<int> pos = {1, 10, 100, 1000, 10000, 100000, 1000000};
  for (auto p : pos)
    prod *= (num[p] - '0');
  std::cout << prod << std::endl;
  return 0;
}
