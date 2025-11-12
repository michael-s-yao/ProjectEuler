#include<boost/multiprecision/cpp_int.hpp>
#include<iostream>
#include<string>
#include<unordered_set>

boost::multiprecision::cpp_int pow10_int(int n) {
  boost::multiprecision::cpp_int r = 1;
  for (int i = 0; i < n; i++)
    r *= 10;
  return r;
}

boost::multiprecision::cpp_int sqrt(boost::multiprecision::cpp_int& n) {
  if (n == 0)
    return 0;
  std::string s = n.convert_to<std::string>();
  boost::multiprecision::cpp_int l = 0, m, h = pow10_int((s.size() + 1) / 2);
  while (l < h) {
    m = (l + h + 1) >> 1;
    if (m * m <= n)
      l = m;
    else
      h = m - 1;
  }
  return l;
}

bool is_perfect_square(int n) {
  if (n < 0)
    return false;
  else if (n < 2)
    return true;
  int r = 1;
  while ((r + 1) * (r + 1) <= n)
    r++;
  return r * r == n;
}

int main() {
  const int n_digits = 100, maxn = 100;
  const boost::multiprecision::cpp_int fact = pow10_int(2 * (n_digits - 1));

  int total = 0;
  boost::multiprecision::cpp_int root;
  for (int n = 1; n <= maxn; n++) {
    if (is_perfect_square(n))
      continue;
    root = sqrt(boost::multiprecision::cpp_int(n) * fact);
    for (const char& c : root.convert_to<std::string>())
      total += (c - '0');
  }
  std::cout << total << std::endl;
  return 0;
}
