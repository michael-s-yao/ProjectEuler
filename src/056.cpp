#include<iostream>
#include<string>
#include<vector>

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
  for (size_t i = 0; i < prod.size(); i++)
    maxlen = maxlen > prod[i].size() ? maxlen : prod[i].size();

  for (size_t i = 0; i < prod.size(); i++)
    while (prod[i].size() < maxlen)
      prod[i].insert(0, 1, '0');

  digit = 0;
  std::string sum;
  for (int j = static_cast<int>(maxlen) - 1; j >= 0; j--) {
    for (size_t i = 0; i < prod.size(); i++)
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

std::string pow(int x, int y) {
  std::string p = "1";
  for (int i = 0; i < y; i++)
    p = smult(p, x);
  return p;
}

int sum_of_digits(std::string n) {
  int sum = 0;
  for (const char& c : n)
    sum += (c - '0');
  return sum;
}

int main() {
  int maxsum = -1, tmp;
  for (int a = 1; a < 100; a++)
    for (int b = 1; b < 100; b++)
      if ((tmp = sum_of_digits(pow(a, b))) > maxsum)
        maxsum = tmp;
  std::cout << maxsum << std::endl;
  return 0;
}
