#include<algorithm>
#include<iostream>
#include<string>

std::string add(std::string a, std::string b) {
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
  std::string num = "3", den = "2", tmp;
  int x = 0;
  for (int i = 0; i < 1000; i++) {
    tmp = add(num, den);
    num = add(tmp, den);
    den = tmp;
    x += num.size() > den.size();
    tmp.clear();
  }
  std::cout << x << std::endl;
  return 0;
}
