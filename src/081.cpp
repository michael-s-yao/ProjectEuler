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
  const std::string fn = "docs/0081_matrix.txt";
  const uint64_t pinf = std::numeric_limits<uint64_t>::max();
  std::vector<std::vector<uint64_t>> data = read_data(fn);

  std::vector<uint64_t> dp(data[0].size(), pinf);
  dp[0] = data[0][0];

  uint64_t left, top;
  for (size_t i = 0; i < data.size(); i++) {
    for (size_t j = 0; j < data[0].size(); j++) {
      if (i == 0 && j == 0)
        continue;
      top = (i > 0) ? dp[j] : pinf;
      left = (j > 0) ? dp[j - 1] : pinf;
      dp[j] = data[i][j] + ((top > left) ? left : top);
    }
  }

  std::cout << dp[dp.size() - 1] << std::endl;;
  return 0;
}
