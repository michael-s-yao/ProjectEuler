#include<cmath>
#include<iostream>

long T(long n) {
  return (n * (n + 1)) / 2;
}

bool is_pentagonal(long n) {
  long r = static_cast<long>(std::sqrt((24 * n) + 1));
  if (r * r != (24 * n) + 1)
    return false;
  return (r + 1) % 6 == 0;
}

bool is_hexagonal(long n) {
  long r = static_cast<long>(std::sqrt((8 * n) + 1));
  if (r * r != (8 * n) + 1)
    return false;
  return (r + 1) % 4 == 0;
}

int main() {
  long n = 286, tmp;
  while ((tmp = T(n++))) {
    if (is_pentagonal(tmp) && is_hexagonal(tmp))
      break;
  }
  std::cout << tmp << std::endl;
  return 0;
}
