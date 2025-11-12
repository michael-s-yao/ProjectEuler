#include<algorithm>
#include<cmath>
#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
#include<unordered_map>
#include<unordered_set>
#include<vector>

std::vector<std::string> read_data(const std::string& filename) {
  std::ifstream in(filename);
  if (!in) {
    std::cerr << "Error: Could not open " << filename << std::endl;
    exit(1);
  }
  std::string all;
  std::getline(in, all);
  std::vector<std::string> words;
  std::string word;
  std::stringstream ss(all);
  while (std::getline(ss, word, ','))
    words.push_back(word.substr(1, word.size() - 2));
  return words;
}

std::vector<int> squares_of_len(int len) {
  std::vector<int> out;
  int low = 1, high;
  for (int i = 1; i < len; i++)
    low *= 10;
  high = (10 * low) - 1;
  low = static_cast<int>(std::ceil(std::sqrt(low)));
  high = static_cast<int>(std::ceil(std::sqrt(high)));
  for (int r = low; r <= high; r++)
    out.push_back(r * r);
  return out;
}

std::pair<bool, std::vector<int>> build_mapping(
  const std::string& word, const std::string& numstr
) {
  std::vector<int> map_c2d(26, -1), map_d2c(10, -1);
  for (size_t i = 0; i < word.size(); ++i) {
    int c = word[i] - 'A', d = numstr[i] - '0';
    if (map_c2d[c] == -1) {
      if (map_d2c[d] != -1)
        return std::make_pair(false, map_c2d);
      map_c2d[c] = d, map_d2c[d] = c;
    } else if (map_c2d[c] != d) {
      return std::make_pair(false, map_c2d);
    }
  }
  if (map_c2d[word[0] - 'A'] == 0)
    return std::make_pair(false, map_c2d);
  return std::make_pair(true, map_c2d);
}

int main() {
  std::vector<std::string> words = read_data("docs/0098_words.txt");
  int maxlen = -1;
  for (const std::string& word : words)
    maxlen = std::max(maxlen, static_cast<int>(word.size()));

  std::unordered_map<std::string, std::vector<std::string>> groups;
  std::string tmp;
  for (const std::string& w : words) {
    tmp = w;
    std::sort(tmp.begin(), tmp.end());
    groups[tmp].push_back(w);
  }

  std::unordered_map<int, std::vector<std::pair<std::string, int>>> sq_by_len;
  std::unordered_map<int, std::unordered_set<int>> sq_set_by_len;
  std::vector<int> sqs;
  std::vector<std::pair<std::string, int>> arr;
  std::unordered_set<int> sset;
  for (int len = 1; len <= maxlen; len++) {
    if (!(sqs = squares_of_len(len)).size())
      continue;
    for (const int& sq : sqs) {
      arr.push_back(std::make_pair(std::to_string(sq), sq));
      sset.insert(sq);
    }
    sq_by_len[len] = arr, sq_set_by_len[len] = sset;
  }

  int best = 0, mval;
  std::pair<bool, std::vector<int>> res;
  for (std::pair<std::string, std::vector<std::string>> kv : groups) {
    if (kv.second.size() < 2)
      continue;
    for (size_t i = 0; i + 1 < kv.second.size(); i++) {
      for (size_t j = i + 1; j < kv.second.size(); j++) {
        if (kv.second[i].size() != kv.second[j].size())
          continue;
        for (std::pair<std::string, int> p : sq_by_len[kv.second[i].size()]) {
          if (!(res = build_mapping(kv.second[i], p.first)).first)
            continue;
          std::string mapped;
          for (size_t k = 0; k < kv.second[i].size(); k++)
            mapped.push_back(res.second[kv.second[j][k] - 'A'] + '0');
          if (mapped[0] == '0')
            continue;
          mval = std::stoi(mapped);
          if (sq_set_by_len[kv.second[i].size()].count(mval))
            best = std::max(best, std::max(p.second, mval));
        }
      }
    }
  }

  std::cout << best << std::endl;
  return 0;
}
