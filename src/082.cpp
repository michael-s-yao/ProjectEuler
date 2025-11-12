#include<fstream>
#include<iostream>
#include<limits>
#include<string>
#include<sstream>
#include<vector>

std::vector<std::vector<uint64_t>> read_data(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open the file." << std::endl;
    exit(1);
  }
  std::vector<std::vector<uint64_t>> data;
  std::string line, tok;
  while (std::getline(file, line)) {
    std::vector<uint64_t> row;
    std::stringstream ss(line);
    while (std::getline(ss, tok, ','))
      row.push_back(std::stoi(tok));
    data.push_back(row);
  }
  file.close();
  return data;
}

int main() {
  const std::string fn = "docs/0082_matrix.txt";
  const uint64_t pinf = std::numeric_limits<uint64_t>::max();
  std::vector<std::vector<uint64_t>> data = read_data(fn);

  std::vector<uint64_t> dp;
  for (size_t i = 0; i < data.size(); i++)
    dp.push_back(data[i][0]);

  std::vector<uint64_t> tmp;
  for (size_t j = 1; j < data[0].size(); j++) {
    for (size_t i = 0; i < data.size(); i++)
      tmp.push_back(dp[i] + data[i][j]);
    for (size_t i = 1; i < tmp.size(); i++)
      if (tmp[i - 1] + data[i][j] < tmp[i])
        tmp[i] = tmp[i - 1] + data[i][j];
    for (int i = tmp.size() - 2; i >= 0; i--)
      if (tmp[i + 1] + data[i][j] < tmp[i])
        tmp[i] = tmp[i + 1] + data[i][j];
    dp.swap(tmp);
    tmp.clear();
  }

  uint64_t best = pinf;
  for (size_t i = 0; i < dp.size(); i++)
    best = (best > dp[i]) ? dp[i] : best;
  std::cout << best << std::endl;
  return 0;
}
