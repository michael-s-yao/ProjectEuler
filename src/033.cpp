#include<iostream>
#include<string>

bool is_curious(int num, int den) {
  if (num >= 100 || num <= 9 || den >= 100 || den <= 9 || num >= den)
    return false;
  int tnum, tden;
  for (int i = 1; i < 10; i++) {
    if ((num % 10 != i && num / 10 != i) || (den % 10 != i && den / 10 != i))
      continue;
    tnum = num % 10 == i ? num / 10 : num % 10;
    tden = den % 10 == i ? den / 10 : den % 10;
    if (tnum * den == tden * num)
      return true;
  }
  return false;
}

void simplify(int &num, int &den) {
  int tmp, a = num > den ? num : den, b = num > den ? den : num;
  while (b != 0) {
    tmp = b;
    b = a % b, a = tmp;
  }
  den /= a, num /= a;
}

int main() {
  int tnum = 1, tden = 1;
  for (int num = 10; num < 98; num++)
    for (int den = num + 1; den < 99; den++)
      if (is_curious(num, den))
        tnum *= num, tden *= den;
  simplify(tnum, tden);
  std::cout << tden << std::endl;
  return 0;
}
