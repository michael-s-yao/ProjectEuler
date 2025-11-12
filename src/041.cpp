#include<iostream>
#include<string>

bool is_pandigital(int n) {
  if (n <= 0 || n > 999999999)
    return false;
  std::string s = std::to_string(n);
  if (s.find("0") != std::string::npos)
    return false;

  std::string ref = "1";
  if (n > 10)
    ref.push_back('2');
  if (n > 100)
    ref.push_back('3');
  if (n > 1000)
    ref.push_back('4');
  if (n > 10000)
    ref.push_back('5');
  if (n > 100000)
    ref.push_back('6');
  if (n > 1000000)
    ref.push_back('7');
  if (n > 10000000)
    ref.push_back('8');
  if (n > 100000000)
    ref.push_back('9');

  for (const char &c : ref)
    if (s.find(c) == std::string::npos)
      return false;
  return true;
}

bool is_prime(int n) {
  if (n < 2)
    return false;
  for (int i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

int main() {
  /* All 9-digit pandigital numbers are divisible by 9. */
  int n = 87654322;
  while (n--)
    if (is_pandigital(n) && is_prime(n))
      break;
  std::cout << n << std::endl;
  return 0;
}
