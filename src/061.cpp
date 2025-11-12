#include<cmath>
#include<iostream>
#include<set>
#include<vector>

bool is_triangle(long n) {
  long r = static_cast<long>(std::sqrt((8 * n) + 1));
  if (r * r != (8 * n) + 1)
    return false;
  return (r - 1) % 2 == 0;
}

bool is_square(long n) {
  long r = static_cast<long>(std::sqrt(n));
  return (r * r == n);
}

bool is_pentagonal(long n) {
  long r = static_cast<long>(std::sqrt((24 * n) + 1));
  if (r * r != (24 * n) + 1)
    return false;
  return (r + 1) % 6 == 0;
}

bool is_hexagonal(long n) {
  long r = static_cast<long>(std::sqrt((8 * n) + 1));
  if (r * r != (8 * n) + 1)
    return false;
  return (r + 1) % 4 == 0;
}

bool is_heptagonal(long n) {
  long r = static_cast<long>(std::sqrt((40 * n) + 9));
  if (r * r != (40 * n) + 9)
    return false;
  return (r + 3) % 10 == 0;
}

bool is_octagonal(long n) {
  long r = static_cast<long>(std::sqrt((3 * n) + 1));
  if (r * r != (3 * n) + 1)
    return false;
  return (r + 1) % 3 == 0;
}

void search(
  std::vector<long>& cycle,
  std::vector<std::set<long>>& sets,
  std::vector<bool>& used,
  bool& found
) {
  if (found)
    return;

  if (cycle.size() < sets.size()) {
    for (size_t i = 0; i < sets.size(); i++) {
      if (used[i])
        continue;
      for (const long& x : sets[i]) {
        if (cycle.size() == 0 || (x / 100) == cycle[cycle.size() - 1] % 100) {
          cycle.push_back(x);
          used[i] = true;
          search(cycle, sets, used, found);
          used[i] = false;
          cycle.pop_back();
        }
      }
    }
  } else {
    found = ((cycle[0] / 100) == cycle[cycle.size() - 1] % 100);
    for (const bool& b : used)
      found = found && b;
    if (found) {
      long sum = 0;
      for (const long& x : cycle)
        sum += x;
      std::cout << sum << std::endl;
    }
  }
}

int main() {
  const std::vector<bool(*)(long )> test_funcs = {
    is_triangle,
    is_square,
    is_pentagonal,
    is_hexagonal,
    is_heptagonal,
    is_octagonal
  };
  std::vector<std::set<long>> sets;
  std::vector<bool> used;

  for (size_t i = 0; i < test_funcs.size(); i++) {
    sets.push_back(std::set<long>()), used.push_back(false);
    for (long n = 1000; n <= 9999; n++)
      if (test_funcs[i](n))
        sets[i].insert(n);
  }

  bool found = false;
  std::vector<long> cycle;
  search(cycle, sets, used, found);
  return 0;
}
