#include<iostream>

bool is_fifth_power_of_digits(uint64_t n) {
  uint64_t sum = 0, digit, tmp = n;
  while (tmp > 0) {
    digit = tmp % 10;
    sum += digit * digit * digit * digit * digit;
    tmp /= 10;
  }
  return sum == n;
}

int main() {
  uint64_t sum = 0;
  for (uint64_t n = 2; n < 1000000; n++)
    sum += is_fifth_power_of_digits(n) * n;
  std::cout << sum << std::endl;
  return 0;
}
