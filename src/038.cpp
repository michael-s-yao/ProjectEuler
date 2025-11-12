#include<iostream>
#include<string>

bool is_pandigital(std::string& s) {
  if (s.size() != 9)
    return false;
  for (int i = 1; i < 10; i++)
    if (s.find(i + '0') == std::string::npos)
      return false;
  return true;
}

int main() {
  std::string s;
  int c, best = -1;
  for (int i = 1; i < 10000; i++) {
    s.clear(), c = 1;
    while (s.size() < 9)
      s.append(std::to_string(c++ * i));
    if (is_pandigital(s) && std::stoi(s) > best)
      best = std::stoi(s);
  }
  std::cout << best << std::endl;
  return 0;
}
