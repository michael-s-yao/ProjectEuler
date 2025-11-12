#include<iostream>
#include<set>

int square_of_digits(int n) {
  int sum = 0;
  while (n > 0) {
    sum += (n % 10) * (n % 10);
    n = n / 10;
  }
  return sum;
}

int main() {
  std::set<int> one, eightynine, tmp;
  int maxn = 10000000, m;
  for (int n = 1; n < maxn; n++) {
    if (one.find(n) != one.end())
      continue;
    else if (eightynine.find(n) != eightynine.end())
      continue;
    m = n;
    while ((tmp.find(1) == tmp.end()) && (tmp.find(89) == tmp.end())) {
      tmp.insert(n);
      n = square_of_digits(n);
    }
    n = m;
    for (const int& x : tmp) {
      if (tmp.find(1) != tmp.end())
        one.insert(x);
      else
        eightynine.insert(x);
    }
    tmp.clear();
  }
  std::cout << eightynine.size() << std::endl;
}
