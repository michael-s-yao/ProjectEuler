#include<fstream>
#include<functional>
#include<iostream>
#include<map>
#include<queue>
#include<set>
#include<sstream>
#include<string>

std::vector<std::string> read_data(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open the file." << std::endl;
    exit(1);
  }
  std::vector<std::string> data;
  std::string line;
  while (std::getline(file, line))
    data.push_back(std::to_string(std::stoi(line)));
  file.close();
  return data;
}

int main() {
  std::set<char> nodes;
  std::map<char, std::set<char>> adj;
  std::map<char, int> indeg;

  const std::string fn = "docs/0079_keylog.txt";
  std::vector<std::string> data = read_data(fn);

  for (const std::string& s : data) {
    for (const char& c : s) {
      nodes.insert(c);
      if (!indeg.count(c))
        indeg[c] = 0;
    }
    for (size_t i = 0; i + 1 < s.size(); i++) {
      if (s[i] == s[i + 1])
        continue;
      if (!adj[s[i]].count(s[i + 1]))
        adj[s[i]].insert(s[i + 1]), indeg[s[i + 1]] += 1;
    }
  }

  std::priority_queue<char, std::vector<char>, std::greater<char>> q;
  for (const char& c : nodes)
    if (indeg[c] == 0)
      q.push(c);

  std::string result;
  char z;
  while (!q.empty()) {
    z = q.top();
    q.pop();
    result.push_back(z);
    for (const char& x : adj[z])
      if (--indeg[x] == 0)
        q.push(x);
  }

  if (result.size() != nodes.size())
    return 1;

  std::cout << result << std::endl;
  return 0;
}
