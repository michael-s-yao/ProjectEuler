#include <iostream>

int main() {
  const uint64_t target = 2000000, maxd = 1000;
  uint64_t best_diff = -1, best_area, n, diff;
  for (uint64_t x = 1; x <= maxd; x++) {
    for (uint64_t y = x; y <= maxd; y++) {
      n = (x * (x + 1) / 2) * (y * (y + 1) / 2);
      diff = (n > target) ? n - target : target - n;
      if (diff < best_diff || best_diff < 0)
        best_diff = diff, best_area = x * y;
    }
  }
  std::cout << best_area << std::endl;
  return 0;
}
