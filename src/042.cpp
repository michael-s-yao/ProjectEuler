#include<fstream>
#include<iostream>
#include<string>
#include<vector>

std::vector<std::string> words(const std::string filepath) {
  std::ifstream f(filepath);
  if (!f.is_open())
    exit(EXIT_FAILURE);

  std::vector<std::string> w;
  std::string line;
  while (std::getline(f, line, ',')) {
    line = line.substr(1);
    line.pop_back();
    w.push_back(line);
  }
  f.close();
  return w;
}

bool is_triangle_word(std::string s) {
  int val = 0, n = 1;
  for (size_t i = 0; i < s.size(); i++)
    val += (s[i] - 'A' + 1);
  while (n * (n + 1) < 2 * val) 
    n++;
  return (n * (n + 1) == 2 * val);
}

int main() {
  const std::vector<std::string> all_words = words("docs/0042_words.txt");
  size_t count = 0;
  for (std::string w : all_words)
    count += is_triangle_word(w);
  std::cout << count << std::endl;
  return 0;
}
