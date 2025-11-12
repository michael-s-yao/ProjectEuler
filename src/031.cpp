#include<iostream>
#include<map>
#include<vector>

const std::vector<int> coins = {1, 2, 5, 10, 20, 50, 100, 200};

size_t count(
  int amount, size_t coin_idx, std::map<std::pair<int, size_t>, size_t> &mem
) {
  if (amount == 0)
    return 1;
  else if (amount < 0 || coin_idx >= coins.size())
    return 0;
  std::pair<int, size_t> key = std::make_pair(amount, coin_idx);
  if (mem.find(key) != mem.end())
    return mem[key];
  return mem[key] = count(amount - coins[coin_idx], coin_idx, mem) + (
    count(amount, coin_idx + 1, mem)
  );
}

int main() {
  const int target = 200;
  std::map<std::pair<int, size_t>, size_t> mem;
  std::cout << count(target, 0, mem) << std::endl;
  return 0;
}
