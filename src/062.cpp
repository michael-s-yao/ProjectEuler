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

std::string cube(int n) {
  std::string s = std::to_string(n);
  std::string s2 = smult(s, s);
  return smult(s2, s);
}

bool is_permutation(std::string& s1, std::string& s2) {
  if (s1.size() != s2.size())
    return false;

  std::vector<int> freq(256, 0);
  for (unsigned char c : s1)
    ++freq[c];
  for (unsigned char c : s2)
    if (--freq[c] < 0)
      return false;
  return true;
}

bool search(
  std::vector<std::string>& nums,
  std::vector<int>& counts,
  const int targ
) {
  if (nums.size() == 0)
    return false;

  for (size_t i = 0; i + 1 < nums.size(); i++) {
    counts[i] += is_permutation(nums[i], nums[nums.size() - 1]);
    if (counts[i] != targ)
      continue;
    std::cout << nums[i] << std::endl;
    return true;
  }
  return false;
}

int main() {
  std::vector<std::string> cubes;
  std::vector<int> counts;
  int n = 1;
  while (!search(cubes, counts, 5)) {
    cubes.push_back(cube(n++));
    counts.push_back(1);
  }
  return 0;
}
