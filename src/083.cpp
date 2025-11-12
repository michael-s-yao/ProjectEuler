#include<fstream>
#include<iostream>
#include<limits>
#include<queue>
#include<string>
#include<sstream>
#include<vector>

struct Node {
  int row, col;
  uint64_t val;
};

struct Cmp {
  bool operator()(Node const& a, Node const& b) const {
    return a.val > b.val;
  }
};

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
  const std::string fn = "docs/0083_matrix.txt";
  const uint64_t pinf = std::numeric_limits<uint64_t>::max();
  std::vector<std::vector<uint64_t>> data = read_data(fn);

  std::vector<uint64_t> dp(data[0].size(), pinf);
  dp[0] = data[0][0];

  const int m = data.size(), n = data[0].size();
  std::vector<std::vector<uint64_t>> dist(m, std::vector<uint64_t>(n, pinf));
  std::priority_queue<Node, std::vector<Node>, Cmp> queue;
  dist[0][0] = data[0][0];
  queue.push({0, 0, dist[0][0]});

  const int dr[4] = {-1, 1, 0, 0};
  const int dc[4] = {0, 0, -1, 1};
  uint64_t tmp;
  while (!queue.empty()) {
    Node cur = queue.top(); queue.pop();
    if (cur.val != dist[cur.row][cur.col])
      continue;
    if (cur.row == m - 1 && cur.col == n - 1) {
      std::cout << cur.val << std::endl;
      return 0;
    }
    for (int k = 0; k < 4; k++) {
      int nr = cur.row + dr[k];
      int nc = cur.col + dc[k];
      if (nr < 0 || nr >= n || nc < 0 || nc >= m)
        continue;
      else if ((tmp = cur.val + data[nr][nc]) >= dist[nr][nc])
        continue;
      dist[nr][nc] = tmp;
      queue.push({nr, nc, tmp});
    }
  }
  return 1;
}
