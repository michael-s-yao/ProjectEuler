#include<boost/multiprecision/cpp_int.hpp>
#include<iostream>

bool is_square(uint64_t n) {
  for (uint64_t i = 0; i * i <= n; i++)
    if (i * i == n)
      return true;
  return false;
}

boost::multiprecision::cpp_int minimal_x_for_D(uint64_t D) {
  if (is_square(D))
    return 0;

  uint64_t m = 0, d = 1, a = 0;
  while ((a + 1) * (a + 1) < D)
    a++;
  uint64_t a0 = a;

  boost::multiprecision::cpp_int p, p2 = 0, p1 = 1, q, q2 = 1, q1 = 0;
  while (true) {
    p = (a * p1) + p2, q = (a * q1) + q2;
    if ((p * p) - (D * q * q) == 1)
      return p;
    m = d * a - m;
    d = (D - (m * m)) / d;
    a = (a0 + m) / d;
    p2 = p1, q2 = q1;
    p1 = p, q1 = q;
  }
  return 0;
}

int main() {
  uint64_t Dmax = 1000, bestD = 0;
  boost::multiprecision::cpp_int bestx = 0, x;
  for (uint64_t D = 2; D <= Dmax; D++)
    if ((x = minimal_x_for_D(D)) > bestx)
      bestx = x, bestD = D;
  std::cout << bestD << std::endl;
  return 0;
}
