#include<iostream>
#include<vector>

int main() {
  const std::vector<std::pair<unsigned int, unsigned int>> squares = {
    {0, 1}, {0, 4}, {0, 9}, {1, 6}, {2, 5}, {3, 6}, {4, 9}, {6, 4}, {8, 1}
  };

  std::vector<unsigned int> masks;
  for (int m = 0; m < (1 << 10); m++)
    if (__builtin_popcount(m) == 6)
      masks.push_back(m);

  for (size_t i = 0; i < masks.size(); i++)
    if ((masks[i] & (1 << 6)) || (masks[i] & (1 << 9)))
      masks[i] |= (1 << 6) | (1 << 9);

  int count = 0, is_valid, b;
  for (size_t i = 0; i < masks.size(); i++) {
    for (size_t j = i; j < masks.size(); j++) {
      is_valid = 1;
      for (const std::pair<unsigned int, unsigned int>& p : squares) {
        b = (masks[i] & (1 << p.first)) && (masks[j] & (1 << p.second));
        b += (masks[j] & (1 << p.first)) && (masks[i] & (1 << p.second));
        if (b)
          continue;
        is_valid = 0;
        break;
      }
      count += is_valid;
    }
  }
  std::cout << count << std::endl;
  return 0;
}
