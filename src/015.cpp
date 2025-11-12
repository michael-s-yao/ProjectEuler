#include<iostream>
#include<map>

uint64_t num_paths(
  std::pair<int, int> pos, std::map<std::pair<int, int>, uint64_t> &mem
) {
  int x = pos.first, y = pos.second;
  if (mem.find(pos) != mem.end())
    return mem[pos];
  if (x <= 0 || y <= 0)
    return 1;
  auto up = std::make_pair(x - 1, y), left = std::make_pair(x, y - 1);
  return mem[pos] = num_paths(up, mem) + num_paths(left, mem);
}

int main() {
  std::map<std::pair<int, int>, uint64_t> mem;
  std::cout << num_paths(std::make_pair(20, 20), mem) << std::endl;
  return 0;
}
