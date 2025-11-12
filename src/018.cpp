#include<iostream>
#include<vector>

void find_max_sum(
  std::pair<int, int> pos,
  int curr,
  int &best,
  std::vector<std::vector<int>> &triangle
) {
  curr += triangle[pos.first][pos.second];
  if (pos.first >= static_cast<int>(triangle.size()) - 1)
    best = best > curr ? best : curr;
  else
    for (int i = 0; i <= 1; i++)
      find_max_sum(
        std::make_pair(pos.first + 1, pos.second + i), curr, best, triangle
      );
}

int main() {
  std::vector<std::vector<int>> triangle;
  triangle.push_back({75});
  triangle.push_back({95, 64});
  triangle.push_back({17, 47, 82});
  triangle.push_back({18, 35, 87, 10});
  triangle.push_back({20, 4, 82, 47, 65});
  triangle.push_back({19, 1, 23, 75, 3, 34});
  triangle.push_back({88, 2, 77, 73, 7, 63, 67});
  triangle.push_back({99, 65, 4, 28, 6, 16, 70, 92});
  triangle.push_back({41, 41, 26, 56, 83, 40, 80, 70, 33});
  triangle.push_back({41, 48, 72, 33, 47, 32, 37, 16, 94, 29});
  triangle.push_back({53, 71, 44, 65, 25, 43, 91, 52, 97, 51, 14});
  triangle.push_back({70, 11, 33, 28, 77, 73, 17, 78, 39, 68, 17, 57});
  triangle.push_back({91, 71, 52, 38, 17, 14, 91, 43, 58, 50, 27, 29, 48});
  triangle.push_back({63, 66, 4, 68, 89, 53, 67, 30, 73, 16, 69, 87, 40, 31});
  triangle.push_back(
    {04, 62, 98, 27, 23, 9, 70, 98, 73, 93, 38, 53, 60, 4, 23}
  );

  int best = -1;
  find_max_sum(std::make_pair(0, 0), 0, best, triangle);
  std::cout << best << std::endl;
  return 0;
}
