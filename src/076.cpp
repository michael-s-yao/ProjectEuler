#include <iostream>
#include <vector>

int main() {
  const int n = 100;
  std::vector<int> dp(n + 1, 0);
  dp[0] = 1;

  for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j++)
      dp[j] += dp[j - i];

  std::cout << (dp[n] - 1) << std::endl;
  return 0;
}
