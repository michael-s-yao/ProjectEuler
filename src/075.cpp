#include<iostream>
#include<vector>

int gcd(int a, int b) {
  if (a < 0 || b < 0)
    return -1;
  int tmp;
  while (b > 0) {
    tmp = b;
    b = a % b;
    a = tmp;
  }
  return a;
}

int main() {
  const int maxp = 1500000;
  std::vector<int> n(maxp + 1, 0);

  int p0;
  for (int a = 2; 2 * a * (a + 1) <= maxp; a++) {
    for (int b = 1; b < a; b++) {
      if (((a - b) & 1) == 0)
        continue;
      if (gcd(a, b) != 1)
        continue;
      if ((p0 = 2 * a * (a + b)) > maxp)
        break;
      for (int p = p0; p <= maxp; p += p0)
        n[p]++;
    }
  }

  int result = 0;
  for (int p = 1; p <= maxp; p++)
    result += (n[p] == 1);
  std::cout << result << std::endl;
  return 0;
}
