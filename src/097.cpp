#include<iostream>

int main() {
  const long a = 28433, p = 7830457;
  long s = 1, mod = 10000000000;
  for (long i = 0; i < p; i++)
    s = (2 * s) % mod;
  std::cout << ((a * s) + 1) % mod << std::endl;
  return 0;
}
