#include<iostream>

std::string sdouble(std::string n) {
  int digit = 0;
  std::string n2;
  for (int i = static_cast<int>(n.size()) - 1; i >= 0; i--) {
    if ((n[i] - '0') > 9 || (n[i] - '0') < 0)
      continue;
    digit += (n[i] - '0') * 2;
    n2.insert(0, 1, '0' + (digit % 10));
    digit /= 10;
  }
  while (digit % 10) {
    n2.insert(0, 1, '0' + (digit % 10));
    digit /= 10;
  }
  return n2;
}

int main() {
  std::string n = "1";
  for (int i = 0; i < 1000; i++)
    n = sdouble(n);

  size_t sum = 0;
  for (int i = 0; i < static_cast<int>(n.size()); i++)
    sum += n[i] - '0';
  std::cout << sum << std::endl;
  return 0;
}
