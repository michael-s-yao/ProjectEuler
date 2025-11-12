#include<iostream>
#include<set>
#include<string>
#include<vector>

bool has_repeated_digits(std::string& s) {
  for (size_t i = 0; i < s.size() - 1; i++)
    for (size_t j = i + 1; j < s.size(); j++)
      if (s[i] == s[j])
        return true;
  return false;
}

void dp(std::string s, std::set<long>& vals) {
  std::vector<int> q = {-1, -1, -1, -1, 13, 11, 7, 5, 3, 2, 1};
  std::string tmp;
  if (s.size() == 0) {
    for (int i = 102; i <= 999; i += 17) {
      tmp = std::to_string(i);
      if (!has_repeated_digits(tmp))
        dp(tmp, vals);
    }
  } else if (s.size() >= 3 && s.size() <= 9) {
    for (int i = 0; i < 10; i++) {
      tmp = s; 
      tmp.insert(0, 1, i + '0');
      if (std::stoi(tmp.substr(0, 3)) % q[tmp.size()])
        continue;
      if (has_repeated_digits(tmp))
        continue;

      if (tmp.size() == 10)
        vals.insert(std::stol(tmp));
      else
        dp(tmp, vals);
    }
  } else {
    std::cerr << "Runtime Error" << std::endl;
  }
  tmp.clear();
}

int main() {
  std::set<long> vals;
  dp("", vals);
  long sum = 0;
  for (const long& x : vals)
    sum += x;
  std::cout << sum << std::endl;
  return 0;
}
