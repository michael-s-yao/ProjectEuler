#include<vector>
#include<iostream>
#include<string>

std::string smult(std::string x, int y) {
  int digit, offset = 0;
  std::vector<std::string> prod;
  while (y > 0) {
    digit = 0;
    prod.insert(prod.begin(), "");
    for (int i = 0; i < offset; i++)
      prod[0].push_back('0');
    offset++;
    for (int i = x.size() - 1; i >= 0; i--) {
      if ((x[i] - '0') > 9 || (x[i] - '0') < 0)
        continue;
      digit += (x[i] - '0') * (y % 10);
      prod[0].insert(0, 1, '0' + (digit % 10));
      digit /= 10;
    }
    while (digit % 10) {
      prod[0].insert(0, 1, '0' + (digit % 10));
      digit /= 10;
    }
    y /= 10;
  }

  size_t maxlen = 0;
  for (int i = 0; i < static_cast<int>(prod.size()); i++)
    maxlen = maxlen > prod[i].size() ? maxlen : prod[i].size();

  for (int i = 0; i < static_cast<int>(prod.size()); i++)
    while (prod[i].size() < maxlen)
      prod[i].insert(0, 1, '0');

  digit = 0;
  std::string sum;
  for (int j = static_cast<int>(maxlen) - 1; j >= 0; j--) {
    for (int i = 0; i < static_cast<int>(prod.size()); i++)
      digit += (prod[i][j] - '0');
    sum.insert(0, 1, '0' + (digit % 10));
    digit /= 10;
  }
  while (digit % 10) {
    sum.insert(0, 1, '0' + (digit % 10));
    digit /= 10;
  }
  return sum;
}

int main() {
  const int n = 100;
  std::string x = "1";
  for (int i = 0; i < n; i++) {
    x = smult(x, i + 1);
    while (x[x.size() - 1] == '0')
      x.pop_back();
  }

  int sum = 0;
  for (size_t i = 0; i < x.size(); i++)
    sum += x[i] - '0';
  std::cout << sum << std::endl;
  return 0;
}
