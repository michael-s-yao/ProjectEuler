#include<iostream>

// Isosceles triangle with sides (a, a, b) has height
// h = sqrt(a^2 - (b^2 / 4)) with base b. Area is A = bh/2 and needs to be
// integral. This means a^2 - (b^2 / 4) must be perfect square. If b = a +/- 1,
// then a^3 - (b^2 / 4) = (3a^2 -/+ 2a - 1) / 4 = m^2 for some integer m.
// Define x := 3a -/+ 1. Then x^2 - 4 = 9a^2 -/+ 6a - 3 = 3m^2 and so
// x^2 - 3m^2 = 4 which is a Pell-type equation! Derive recurrence relation:
// a_n = 14a_(n-1) - a_(n-2) -/+ 4.
int main() {
  const uint64_t maxp = 1000000000;

  uint64_t plus0 = 1, plus1 = 5, minus0 = 1, minus1 = 17, sum = 0;
  uint64_t p_plus = (3 * plus1) + 1, p_minus = (3 * minus1) - 1;
  sum += p_plus + p_minus;

  uint64_t next_plus, next_minus;
  while (true) {
    next_plus = (14 * plus1) - plus0 - 4;
    next_minus = (14 * minus1) - minus0 + 4;
    plus0 = plus1, plus1 = next_plus, minus0 = minus1, minus1 = next_minus;
    p_plus = (3 * plus1) + 1, p_minus = (3 * minus1) - 1;
    if (p_plus > maxp && p_minus > maxp)
      break;
    sum += (p_plus  <= maxp) * p_plus;
    sum += (p_minus <= maxp) * p_minus;
  }

  std::cout << sum << std::endl;
  return 0;
}
