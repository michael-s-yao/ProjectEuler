#include<algorithm>
#include<iostream>
#include<limits>
#include<unordered_map>
#include<vector>

int main() {
  const int maxn = 1000000;

  std::vector<int> sod(maxn + 1, 0);
  for (int i = 1; i <= maxn / 2; i++)
    for (int j = 2 * i; j <= maxn; j += i)
        sod[j] += i;

  int best_len = 0, best_min = 0;
  std::vector<bool> processed(maxn + 1, false);
  for (int start = 2; start <= maxn; start++) {
    if (processed[start])
      continue;

    std::unordered_map<int, int> pos;
    std::vector<int> path;
    int cur = start, is_valid, loop_min, loop_len;
    while (true) {
      if (cur <= 0 || cur > maxn || processed[cur]) {
        for (const int& val : path)
          if (val <= maxn)
            processed[val] = true;
        break;
      }
      if (pos.find(cur) != pos.end()) {
        loop_min = std::numeric_limits<int>::max();
        is_valid = 1;
        for (size_t i = pos[cur]; i < path.size(); i++) {
          if (path[i] <= 0 || path[i] > maxn) {
            is_valid = 0;
            break;
          }
          loop_min = std::min(loop_min, path[i]);
        }
        if (
          is_valid && (
            (loop_len = path.size() - pos[cur]) > best_len || (
              loop_len == best_len && loop_min < best_min
            )
          )
        )
          best_len = loop_len, best_min = loop_min;
        for (const int& val : path)
          if (val <= maxn)
            processed[val] = 1;
        break;
      }
      pos[cur] = path.size();
      path.push_back(cur);
      cur = sod[cur];
    }
  }

  std::cout << best_min << std::endl;
  return 0;
}
