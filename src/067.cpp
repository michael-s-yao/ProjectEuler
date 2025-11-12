#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
#include<vector>

std::vector<std::vector<int>> read_data(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open the file." << std::endl;
    exit(1);
  }
  std::vector<std::vector<int>> data;
  std::string line;
  while (std::getline(file, line)) {
    std::stringstream ss(line);
    std::vector<int> row;
    int x;
    while (ss >> x)
      row.push_back(x);
    if (!row.empty())
      data.push_back(row);
  }
  file.close();

  return data;
}

int main() {
  const std::string filename = "docs/0067_triangle.txt";
  std::vector<std::vector<int>> data = read_data(filename);

  std::vector<int> dp(data.back().begin(), data.back().end());
  for (int r = data.size() - 2; r >= 0; r--)
    for (int i = 0; i <= r; i++) 
      dp[i] = data[r][i] + ((dp[i] > dp[i + 1]) ? dp[i] : dp[i + 1]);

  std::cout << dp[0] << std::endl;
  return 0;
}

