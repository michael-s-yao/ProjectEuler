#include<algorithm>
#include<iostream>
#include<string>

std::string sadd(std::string& a, std::string& b) {
  std::string revsum;
  if (a.size() < b.size())
    a = std::string(b.size() - a.size(), '0') + a;
  else if (b.size() < a.size())
    b = std::string(a.size() - b.size(), '0') + b;

  int digit = 0;
  for (int i = a.size() - 1; i >= 0; i--) {
    digit += (a[i] - '0') + (b[i] - '0');
    revsum.push_back((digit % 10) + '0');
    digit /= 10;
  }
  while (digit) {
    revsum.push_back((digit % 10) + '0');
    digit /= 10;
  }
  std::reverse(revsum.begin(), revsum.end());
  return revsum;
}

bool is_lychrel(std::string n, int maxiter) {
  std::string revn;
  for (int i = 0; i < maxiter; i++) {
    revn.clear();
    for (int i = n.size() - 1; i >= 0; i--)
      revn.push_back(n[i]);
    if (n == revn && i > 0)
      return false;
    n = sadd(n, revn); 
  }
  return true;
}

int main() {
  int count = 0;
  for (int d = 2; d < 10000; d++)
     count += is_lychrel(std::to_string(d), 50);
  std::cout << count << std::endl;
  return 0;
}
