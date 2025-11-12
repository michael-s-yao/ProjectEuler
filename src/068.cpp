#include<algorithm>
#include<iostream>
#include<string>
#include<vector>

int main() {
  std::vector<int> p;
  for (int i = 0; i < 10; i++)
    p.push_back(i + 1);

  std::string best, s;
  int s1, s2, s3, s4, s5;
  while (std::next_permutation(p.begin(), p.end())) {
    std::vector<std::vector<int>> lines = {
      {p[0], p[5], p[6]},
      {p[1], p[6], p[7]},
      {p[2], p[7], p[8]},
      {p[3], p[8], p[9]},
      {p[4], p[9], p[5]}
    };

    s1 = lines[0][0] + lines[0][1] + lines[0][2];
    s2 = lines[1][0] + lines[1][1] + lines[1][2];
    s3 = lines[2][0] + lines[2][1] + lines[2][2];
    s4 = lines[3][0] + lines[3][1] + lines[3][2];
    s5 = lines[4][0] + lines[4][1] + lines[4][2];
    if (s1 != s2 || s2 != s3 || s3 != s4 || s4 != s5)
      continue;

    std::vector<int> ext;
    for (const std::vector<int>& line : lines)
      ext.push_back(line[0]);
    int min_ext = *min_element(ext.begin(), ext.end());
    int start = std::find(ext.begin(), ext.end(), min_ext) - ext.begin();

    for (size_t i = 0; i < lines.size(); i++)
      for (const int& x : lines[(start + i) % lines.size()])
        s += std::to_string(x);

    if (s.length() == 16 && s > best)
      best = s;
    s.clear();
  }

  std::cout << best << std::endl;
  return 0;
}
