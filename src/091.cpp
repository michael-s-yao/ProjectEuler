#include<iostream>
#include<vector>

int main() {
  const int N = 50;
  std::vector<std::pair<int, int>> pts;
  for (int x = 0; x <= N; x++)
    for (int y = 0; y <= N; y++)
      if (x + y)
        pts.push_back(std::make_pair(x, y));

  int count = 0, x1, y1, x2, y2;
  for (size_t i = 0; i < pts.size(); i++) {
    x1 = pts[i].first, y1 = pts[i].second;
    for (size_t j = i + 1; j < pts.size(); j++) {
      x2 = pts[j].first, y2 = pts[j].second;
      if (x1 * x2 + y1 * y2 == 0)
        count++;
      else if ((x1 - x2) * x1 + (y1 - y2) * y1 == 0)
        count++;
      else if ((x2 - x1) * x2 + (y2 - y1) * y2 == 0)
        count++;
    }
  }
  std::cout << count << std::endl;
  return 0;
}
