#include<iostream>

int continued_fraction_period(int n) {
  int a0 = 0;
  while ((a0 + 1) * (a0 + 1) <= n)
    a0++;
  if (a0 * a0 == n)
    return 0;

  int m = 0, d = 1, a = a0, period = 0;
  while (a != 2 * a0) {
    m = d * a - m;
    d = (n - (m * m)) / d;
    a = (a0 + m) / d;
    period++;
  }
  return period;
}

int main() {
  int total = 0;
  for (int n = 2; n <= 10000; n++)
    total += (continued_fraction_period(n) % 2);
  std::cout << total << std::endl;
  return 0;
}

