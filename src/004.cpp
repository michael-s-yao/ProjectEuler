#include<algorithm>
#include<iostream>
#include<string>

bool is_palindrome(uint64_t n) {
  std::string w = std::to_string(n), wr = std::to_string(n);
  std::reverse(wr.begin(), wr.end());
  return w.compare(wr) == 0;
}

int main() {
  uint64_t best = 0;
  for (uint64_t x = 100; x <= 999; x++)
    for (uint64_t y = 100; y <= 999; y++)
      if (is_palindrome(x * y) && (x * y) > best)
        best = x * y;
  std::cout << best << std::endl;
  return 0;
}
