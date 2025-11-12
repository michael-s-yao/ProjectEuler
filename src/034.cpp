#include<iostream>
#include<vector>

bool is_curious(int n) {
  const std::vector<int> f = {
    1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880, 3628800
  };

  int sum = 0, tmp = n;
  while (n > 0) {
    sum += f[n % 10];
    n /= 10;
  }

  return sum == tmp;
}

int main() {
  int sum = 0;
  for (int i = 3; i <= 1000000; i++)
    sum += is_curious(i) * i;
  std::cout << sum << std::endl;
  return 0;
}
