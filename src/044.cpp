#include<cmath>
#include<iostream>

int P(int n) {
  return (n * ((3 * n) - 1)) / 2;
}

bool is_pentagonal(int n) {
  int r = static_cast<int>(std::sqrt((24 * n) + 1));
  if (r * r != (24 * n) + 1)
    return false;
  return (r + 1) % 6 == 0;
}

int main() {
  const int maxn = 10000;
  int Pn, Pm, best_diff = -1;
  for (int n = 1; n < maxn; n++) {
    Pn = P(n); 
    for (int m = n - 1; m >= 1; m--) {
      Pm = P(m);
      if (best_diff > 0 && best_diff <= Pn - Pm)
        break;
      if (is_pentagonal(Pn + Pm) && is_pentagonal(Pn - Pm))
        best_diff = Pn - Pm;
    }
  }
  std::cout << best_diff << std::endl;
}
