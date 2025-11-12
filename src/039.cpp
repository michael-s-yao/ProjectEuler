#include<algorithm>
#include<iostream>
#include<set>
#include<tuple>
#include<vector>

bool is_right_triangle(int a, int b, int c) {
  if (a > c)
    std::swap(a, c);
  if (b > c)
    std::swap(b, c);
  return ((a * a) + (b * b) == (c * c));
}

size_t num_solutions(int p) {
  std::set<std::tuple<int, int, int>> sols;
  std::vector<int> tmp;
  for (int a = 1; a < p; a++) {
    for (int b = 1; b < p; b++) {
      if (a + b <= p - a - b || p - a - b <= 0)
        continue;
      if (!is_right_triangle(a, b, p - a - b))
        continue;
      tmp = {a, b, p - a - b};
      std::sort(tmp.begin(), tmp.end());
      sols.emplace(std::make_tuple(tmp[0], tmp[1], tmp[2]));
      tmp.clear();
    }
  }
  return sols.size();
}

int main() {
  int max_sol = 0, best_p, tmp;
  for (int p = 1; p <= 1000; p++)
    if ((tmp = num_solutions(p)) > max_sol)
      max_sol = tmp, best_p = p;
  std::cout << best_p << std::endl;
  return 0;
}
