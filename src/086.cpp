#include<algorithm>
#include<cmath>
#include<iostream>

bool is_perfect_square(int x) {
  if (x < 0)
    return false;
  int r = 0;
  while ((r + 1) * (r + 1) <= x)
    r++;
  return r * r == x;
}

int count_pairs(int s, int M) {
  int low = (1 > s - M) ? 1 : s - M, high = s / 2;
  return ((high < low) ? 0 : high - low + 1);
}

int main() {
  const int targ = 1000000;
  int total = 0, M = 0;
  while (total < targ && ++M)
    for (int s = 2; s <= 2 * M; s++)
      if (is_perfect_square((s * s) + (M * M)))
        total += count_pairs(s, M);
  std::cout << M << std::endl;
  return 0;
}
