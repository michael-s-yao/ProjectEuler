#include<algorithm>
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
  for (int j = maxlen - 1; j >= 0; j--) {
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

std::string sadd(std::string a, std::string b) {
  while (a.size() != b.size()) {
    if (a.size() > b.size())
      b.insert(0, "0");
    else
      a.insert(0, "0");
  }

  std::string sum;
  int digit = 0;
  for (int k = a.size(); k > 0; k--) {
    digit += a[k - 1] - '0' + b[k - 1] - '0';
    sum.push_back((digit % 10) + '0');
    digit /= 10;
  }
  while (digit > 0) {
    sum.push_back((digit % 10) + '0');
    digit /= 10;
  }
  std::reverse(sum.begin(), sum.end());
  return sum;
}

int main() {
  const int n = 1000;
  std::string sum = "0", tmp;
  int i;
  for (i = 1; i <= n; i++) {
    tmp = "1";
    for (int j = 1; j <= i; j++)
      tmp = smult(tmp, i);
    sum = sadd(sum, tmp);
    if (sum.size() > 10)
      sum = sum.substr(sum.size() - 10);
  }
  std::cout << sum << std::endl;
  return 0;
}
