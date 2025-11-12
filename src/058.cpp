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

bool is_prime(int n) {
  if (n <= 1)
    return false;
  for (int p = 2; p * p <= n; p++)
    if (n % p == 0)
      return false;
  return true;
}

int sqrt(int k) {
  int sk = 1;
  while (sk * sk < k)
    sk++;
  if (sk * sk == k)
    return sk;
  return sk - 1;
}

int main() {
  int num_diags = 0, num_primes = 0;

  std::set<int> squares;
  for (int i = 1; i < 1000000; i++)
    squares.insert(i * i);

  std::pair<int, int> pos = std::make_pair(0, 0);
  enum Direction direction = RIGHT;
  int n = 1, k = 1;
  while (true) {
    if (ABS(pos.first) == ABS(pos.second)) {
      num_diags++;
      num_primes += is_prime(k);
    }
    if (k > 1 && squares.count(k) && num_primes * 10 < num_diags)
      break;
    pos = step(pos, direction, n);
    k++;
  }
  std::cout << sqrt(k) << std::endl;
  return 0;
}
