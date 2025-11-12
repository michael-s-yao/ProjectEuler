#include<algorithm>
#include<iostream>
#include<string>
#include<vector>

std::vector<std::string> permutations(int n, std::vector<std::string> x) {
  if (static_cast<int>(x[0].size()) >= n)
    return x;
  std::vector<std::string> nx; 
  for (const std::string &s : x)
    for (int i = 0; i < n; i++)
      if (s.find(i + '0') == std::string::npos)
        nx.push_back(s + std::to_string(i));
  return permutations(n, nx);
}

int main() {
  const int n = 1000000;
  std::vector<std::string> x = permutations(10, {""});
  std::sort(x.begin(), x.end());
  std::cout << x[n - 1] << std::endl;
  return 0;
}
