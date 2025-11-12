#include<cmath>
#include<fstream>
#include<iostream>
#include<string>
#include<tuple>
#include<vector>

int main() {
  std::ifstream f("docs/0099_base_exp.txt");
  if (!f.is_open())
    return 1;

  std::string line;
  std::vector<std::tuple<int, int>> data;
  while (std::getline(f, line)) {
    data.push_back(
      std::make_tuple(
        std::stoi(line.substr(0, line.find(','))),
        std::stoi(line.substr(line.find(',') + 1))
      )
    );
  }

  f.close();

  long double best = -1.0, tmp;
  size_t best_idx;
  for (size_t i = 0; i < data.size(); i++) {
    tmp = static_cast<long double>(std::get<1>(data[i]));
    tmp *= std::log(static_cast<long double>(std::get<0>(data[i])));
    if (tmp > best)
      best_idx = i + 1, best = tmp;
  }
  std::cout << best_idx << std::endl;
  return 0;
}
