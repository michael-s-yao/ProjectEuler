#include<algorithm>
#include<iostream>
#include<string>

bool is_palindrome(std::string s) {
  std::string r = s;
  std::reverse(r.begin(), r.end());
  return s == r;
}

std::string to_binary(int n) {
  if (n <= 0)
    return "0";

  std::string binary;
  while (n > 0)
    binary.push_back((n % 2) + '0'), n /= 2;
  std::reverse(binary.begin(), binary.end());
  return binary;
}

int main() {
  int total = 0;
  for (int i = 1; i <= 1000000; i++)
    if (is_palindrome(std::to_string(i)) && is_palindrome(to_binary(i)))
      total += i;
  std::cout << total << std::endl;
  return 0;
}
