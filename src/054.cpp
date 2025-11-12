#include<algorithm>
#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
#include<unordered_map>
#include<vector>

int val(char r) {
  if (r >= '2' && r <= '9') return r - '0';
  const std::string s = "TJQKA";
  return s.find(r) + 10;
}

std::pair<int, std::vector<int>> eval(std::vector<std::string>& hand) {
  std::vector<int> vals;
  std::vector<char> suits;
  for (auto &c : hand) {
    vals.push_back(val(c[0]));
    suits.push_back(c[1]);
  }
  std::sort(vals.begin(), vals.end(), std::greater<int>());
  std::unordered_map<int, int> freq;
  for (const int& v: vals)
    freq[v]++;
  std::vector<std::pair<int, int>> freq_vec;
  for (std::pair<int, int> pair : freq)
    freq_vec.emplace_back(pair.second, pair.first);
  std::sort(
    freq_vec.begin(),
    freq_vec.end(),
    [](const std::pair<int, int>& a, const std::pair<int, int>& b){
      if (a.first != b.first) return a.first > b.first;
      return a.second > b.second;
    }
  );

  bool flush = true;
  for (size_t i = 1; i < suits.size(); i++) {
    if (suits[i] != suits[0]) {
      flush = false;
      break;
    }
  }

  bool straight = false, consec = true;
  int straight_high = vals[0];
  for (size_t i = 1; i < hand.size(); i++) {
    if (vals[i - 1] - vals[i] != 1) {
      consec = false;
      break;
    }
  }
  if (consec) {
    straight = true;
    straight_high = vals[0];
  } else {
    std::vector<int> vcopy = vals;
    std::sort(vcopy.begin(), vcopy.end());
    if (vcopy == std::vector<int>{2, 3, 4, 5, 14})
      straight = true, straight_high = 5;
  }

  std::vector<int> tiebreak;
  int category = 0;

  if (straight && flush) {
    category = 8;
    tiebreak.push_back(straight_high);
    return {category, tiebreak};
  } else if (freq_vec[0].first == 4) {
    category = 7;
    int quad = freq_vec[0].second;
    int kicker = -1;
    for (const int& v: vals) {
      if (v != quad) {
        kicker = v;
        break;
      }
    }
    tiebreak = {quad, kicker};
    return {category, tiebreak};
  } else if (
    freq_vec[0].first == 3 && freq_vec.size() > 1 && freq_vec[1].first == 2
  ) {
    category = 6;
    tiebreak = {freq_vec[0].second, freq_vec[1].second};
    return {category, tiebreak};
  } else if (flush) {
    category = 5;
    tiebreak = vals;
    return {category, tiebreak};
  } else if (straight) {
    category = 4;
    tiebreak.push_back(straight_high);
    return {category, tiebreak};
  } else if (freq_vec[0].first == 3) {
    category = 3;
    int trip = freq_vec[0].second;
    tiebreak.push_back(trip);
    for (const int& v : vals)
      if (v != trip)
        tiebreak.push_back(v);
    return {category, tiebreak};
  } else if (freq_vec[0].first == 2 && freq_vec[1].first == 2) {
    category = 2;
    int high_pair = freq_vec[1].second;
    if (freq_vec[0].second > freq_vec[1].second)
      high_pair = freq_vec[0].second;
    int low_pair  = freq_vec[1].second;
    if (freq_vec[0].second < freq_vec[1].second)
      low_pair = freq_vec[0].second;
    int kicker = -1;
    for (const int& v: vals) {
      if (v != high_pair && v != low_pair) {
        kicker = v;
        break;
      }
    }
    tiebreak = {high_pair, low_pair, kicker};
    return {category, tiebreak};
  } else if (freq_vec[0].first == 2) {
    category = 1;
    int pair_v = freq_vec[0].second;
    tiebreak.push_back(pair_v);
    for (const int& v: vals)
      if (v != pair_v)
        tiebreak.push_back(v);
    return {category, tiebreak};
  }
  return {0, vals};
}

int main() {
  const std::string filename = "docs/0054_poker.txt";
  std::ifstream fin(filename);
  if (!fin.is_open()) {
    std::cerr << "Error: could not open " << filename << std::endl;
    return 1;
  }

  int player1_wins = 0;
  std::string line, tok;
  std::vector<std::string> tokens;
  while (std::getline(fin, line)) {
    std::stringstream ss(line);
    while (ss >> tok)
      tokens.push_back(tok);

    if (tokens.size() != 10) {
      std::cerr << "Error: malformed input" << std::endl;
      return 1;
    }

    std::vector<std::string> hand_1(tokens.begin(), tokens.begin() + 5);
    std::vector<std::string> hand_2(tokens.begin() + 5, tokens.end());
    std::pair<int, std::vector<int>> e1 = eval(hand_1), e2 = eval(hand_2);

    if (e1.first > e2.first || (e1.first == e2.first && e1.second > e2.second))
      player1_wins++;
    tokens.clear();
  }
  std::cout << player1_wins << std::endl;
}
