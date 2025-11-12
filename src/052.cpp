#include<iostream>
#include<map>
#include<string>

std::map<int, size_t> get_digits(int n) {
  std::map<int, size_t> d;
  while (n > 0) {
    if (d.find(n % 10) != d.end())
      d[n % 10]++;
    else
      d[n % 10] = 1;
    n /= 10;
  }
  return d;
}

int main() {
  int x = 0;
  bool found;
  std::map<int, size_t> tmp;
  while (++x) {
    tmp = get_digits(x), found = true;
    for (int i = 2; i <= 6; i++)
      if (!(found = (tmp == get_digits(i * x))))
        break;
    if (found)
      break;
  }
  std::cout << x << std::endl;
  return 0;
}
