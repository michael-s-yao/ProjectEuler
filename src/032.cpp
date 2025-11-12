#include<algorithm>
#include<iostream>
#include<set>
#include<string>

bool is_pandigital(int a, int b, int c) {
  std::string s = std::to_string(a) + std::to_string(b) + std::to_string(c);
  std::sort(s.begin(), s.end());
  return s == "123456789";
}

int main() {
  const int max_n = 9999;
  std::set<int> prods;
  for (int i = 1; i < max_n; i++) {
    for (int j = i + 1; j <= max_n; j++) {
      if (i * j > max_n)
        break;
      if (is_pandigital(i, j, i * j))
        prods.insert(i * j);
    }
  }

  int sum = 0;
  for (const int& n : prods)
    sum += n;
  std::cout << sum << std::endl;
  return 0;
}
