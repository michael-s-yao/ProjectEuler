#include<algorithm>
#include<iostream>
#include<string>
#include<vector>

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
  size_t idx = 2, num_digits = 1000;
  std::string n, n1 = "1", n2 = "1";
  while (n.size() < num_digits) {
    n = add(n1, n2);
    n2 = n1;
    n1 = n;
    idx++;
  }
  std::cout << idx << std::endl;
  return 0;
}
