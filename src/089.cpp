#include<fstream>
#include<iostream>
#include<string>
#include<unordered_map>
#include<vector>

int roman_to_int(std::string &s) {
  static std::unordered_map<char, int> val = {
    {'I', 1},
    {'V', 5},
    {'X', 10},
    {'L', 50},
    {'C', 100},
    {'D', 500},
    {'M', 1000}
  };
  int total = 0;
  for (size_t i = 0; i < s.size(); i++)
    total += val[s[i]] * (
      1 - (2 * (i + 1 < s.size() && val[s[i + 1]] > val[s[i]]))
    );
  return total;
}

std::string int_to_roman(int num) {
  static std::vector<std::pair<int, std::string>> map = {
    {1000, "M"},
    {900, "CM"},
    {500, "D"},
    {400, "CD"},
    {100, "C"},
    {90, "XC"},
    {50, "L"},
    {40, "XL"},
    {10, "X"},
    {9, "IX"},
    {5, "V"},
    {4, "IV"},
    {1, "I"}
  };
  std::string res;
  for (const std::pair<int, std::string>& p : map)
    while (num >= p.first)
      num -= p.first, res += p.second;
  return res;
}

int main() {
  std::ifstream file("docs/0089_roman.txt");
  std::string line;
  int saved = 0;
  while (getline(file, line))
    saved += line.size() - int_to_roman(roman_to_int(line)).size();
  std::cout << saved << '\n';
  return 0;
}
