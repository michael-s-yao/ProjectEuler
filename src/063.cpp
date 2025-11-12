#include<iostream>
#include<string>
#include<vector>

std::string smult(std::string& a, std::string& b) {
  std::vector<int> res(a.size() + b.size(), 0);
  int da, db, carry, sum, pos;
  for (size_t i = 0; i < a.size(); i++) {
    da = a[a.size() - 1 - i] - '0';
    carry = 0;
    for (size_t j = 0; j < b.size(); j++) {
      db = b[b.size() - 1 - j] - '0';
      sum = res[i + j] + (da * db) + carry;
      res[i + j] = sum % 10;
      carry = sum / 10;
    }
    pos = i + b.size();
    while (carry) {
      long sum = res[pos] + carry;
      res[pos++] = sum % 10;
      carry = sum / 10;
    }
  }

  std::string out;
  int idx = res.size() - 1;
  while (idx > 0 && res[idx] == 0)
    idx--;
  for (; idx >= 0; idx--)
    out.push_back(char('0' + res[idx]));
  return out;
}

std::string pow(int n, int p) {
  std::string s = std::to_string(n), pow = "1";
  for (int i = 1; i <= p; i++)
    pow = smult(pow, s);
  return pow;
}

int main() {
  const int maxn = 100;
  int b, count = 0, tmp;
  for (int n = 1; n <= maxn; n++) {
    b = 1; 
    while ((tmp = pow(b++, n).size()) <= n)
      count += (tmp == n);
  }
  std::cout << count << std::endl;
  return 0;
}
