#include<iostream>
#include<set>

#define ABS(x) ((x) < 0 ? -(x) : (x))

enum Direction {
  LEFT, RIGHT, DOWN, UP
};

std::pair<int, int> step(std::pair<int, int> pos, enum Direction &direction, int &n) {
  if (n <= 0) {
    if (direction == RIGHT)
      direction = UP, n = 1 + 2 * ABS(pos.second);
    else if (direction == UP)
      direction = LEFT, n = 2 * ABS(pos.first);
    else if (direction == LEFT)
      direction = DOWN, n = 2 * ABS(pos.second);
    else
      direction = RIGHT, n = 1 + 2 * ABS(pos.first);
  }

  n--;
  if (direction == RIGHT)
    return std::make_pair(pos.first + 1, pos.second);
  if (direction == UP)
    return std::make_pair(pos.first, pos.second + 1);
  if (direction == LEFT)
    return std::make_pair(pos.first - 1, pos.second);
  return std::make_pair(pos.first, pos.second - 1);
}

int main() {
  uint64_t sum = 0;

  std::pair<int, int> pos = std::make_pair(0, 0);
  enum Direction direction = RIGHT;
  int n = 1, k = 1, len = 1001;
  while (k <= len * len) {
    sum += (ABS(pos.first) == ABS(pos.second)) * (k++);
    pos = step(pos, direction, n);
  }
  std::cout << sum << std::endl;
  return 0;
}
