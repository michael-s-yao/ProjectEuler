#include<iostream>
#include<tuple>

void step_date(std::tuple<int, int, int> &date) {
  int m = std::get<0>(date), d = std::get<1>(date), y = std::get<2>(date);

  int maxd;
  if (m == 2)
    maxd = 28 + (y % 4 == 0 && ((y % 100) || y % 400 == 0));
  else if (m == 9 || m == 4 || m == 6 || m == 11)
    maxd = 30;
  else
    maxd = 31;

  if (d < maxd)
    date = std::make_tuple(m, d + 1, y);
  else if (m == 12)
    date = std::make_tuple(1, 1, y + 1);
  else
    date = std::make_tuple(m + 1, 1, y);
}

void step_day(int &day) {
  day = day >= 7 ? 1 : day + 1;
}

int main() {
  int day = 2, count = 0;
  std::tuple<int, int, int> date = std::make_tuple(1, 1, 1900);
  while (std::get<2>(date) <= 2000) {
    count += (std::get<2>(date) > 1900 && std::get<1>(date) == 1 && day == 1);
    step_day(day), step_date(date);
  }
  std::cout << count << std::endl;
  return 0;
}
