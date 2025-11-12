#include<iostream>

int main() {
  int dp, r, q, bestq = -1, bestd;
  for (int d = 2; d < 1000; d++) {
    dp = d;
    while (dp % 2 == 0)
      dp /= 2;
    while (dp % 5 == 0)
      dp /= 5;
    if (dp == 1)
      continue;
    r = 10 % dp, q = 1;
    while (r != 1) {
      r = (10 * r) % dp;
      q += 1;
    }
    if (q > bestq) 
      bestq = q, bestd = dp;
  }
  std::cout << bestd << std::endl;
  return 0;
}
