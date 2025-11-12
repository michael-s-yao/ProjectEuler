#include<iostream>

// (B / T) * ((B - 1) / (T - 1)) = 1 / 2
// ==> 2B(B - 1) = T(T - 1)
// Define b = 2B - 1 and t = 2T - 1.
// ==> (b + 1)(b - 1) / 2 = (t + 1)(t - 1) / 4
// ==> 2b^2 - 2 = t^2 - 1
// ==> t^2 - 2b^2 = -1
// ==> https://math.stackexchange.com/questions/531833
// t_{n + 1} = 3t_n + 4b_n and b_{n + 1} = 2t_n + 3b_n
// Iterate until T > 10^12 (and so t > 5 x 10^11 - 1).
int main() {
  uint64_t t = 1, b = 1, ttmp, btmp;
  const uint64_t tmax = 500000000000 - 1;
  while (t <= tmax) {
    ttmp = (3 * t) + (4 * b);
    btmp = (2 * t) + (3 * b);
    t = ttmp; b = btmp;
  }
  std::cout << (b + 1) / 2 << std::endl;
  return 0;
}
