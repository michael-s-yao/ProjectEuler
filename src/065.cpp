#include<algorithm>
#include<iostream>
#include<string>
#include<vector>

std::string sadd(std::string& a, std::string& b) {
  int i = a.size() - 1, j = b.size() - 1;
  int carry = 0, da, db, s;
  std::string out;

  while (i >= 0 || j >= 0 || carry) {
    da = (i >= 0) ? (a[i] - '0') : 0;
    db = (j >= 0) ? (b[j] - '0') : 0;
    s = da + db + carry;
    carry = s / 10;
    out.push_back('0' + (s % 10));
    i--;
    j--;
  }

  std::reverse(out.begin(), out.end());
  i = 0;
  while (i + 1 < static_cast<int>(out.size()) && out[i] == '0')
    i++;
  return out.substr(i);
}

std::string smult(std::string& a, std::string& b) {
  std::vector<int> res(a.size() + b.size(), 0);
  int da, db, carry, sum, pos;
  for (int i = 0; i < static_cast<int>(a.size()); i++) {
    da = a[a.size() - 1 - i] - '0';
    carry = 0;
    for (int j = 0; j < static_cast<int>(b.size()); j++) {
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

int frac_expansion_e(int pos) {
  if (pos % 3 == 2)
    return 2 * (pos + 1) / 3;
  return 1 + (pos == 0);
}

int main() {
  std::string a, p1 = "2", p2 = "1", tmp;
  // See the following link for a description of the recursive algorithm:
  // https://math.stackexchange.com/questions/4017121
  for (int i = 2; i <= 100; i++) {
    tmp = p1;
    a = std::to_string(frac_expansion_e(i - 1));
    p1 = smult(a, p1);
    p1 = sadd(p1, p2);
    p2 = tmp;
  }

  int sum = 0;
  for (const char& c : p1)
    sum += c - '0';
  std::cout << sum << std::endl;
  return 0;
}
