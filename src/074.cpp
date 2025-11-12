#include<iostream>
#include<vector>

int dfactorial(int n) {
  const std::vector<int> df = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};
  int sum = 0;
  while (n > 0) {
    sum += df[n % 10];
    n /= 10;
  }
  return sum;
}

int main() {
  const int maxn = 1000000, targ = 60;

  std::vector<int> chain_len(maxn, 0), seen_at(maxn, 0), pos(maxn, 0), seq;
  int iter = 0, answer_count = 0, curr, known, val;

  for (int start = 1; start < maxn; start++) {
    iter++;
    curr = start;
    while (true) {
      if (curr < maxn && chain_len[curr] > 0 && seq.size()) {
        known = chain_len[curr];
        for (int i = seq.size() - 1; i >= 0; i--) {
          known += 1;
          val = seq[i];
          if (val < maxn)
            chain_len[val] = known;
        }
        break;
      }

      if (curr < maxn && seen_at[curr] == iter) {
        for (int i = pos[curr]; i < static_cast<int>(seq.size()); i++) {
          val = seq[i];
          if (val < maxn)
            chain_len[val] = seq.size() - pos[curr];
        }
        for (int i = pos[curr] - 1; i >= 0; i--) {
          val = seq[i];
          if (val < maxn)
            chain_len[val] = chain_len[seq[i + 1]] + 1;
        }
        break;
      }

      if (curr < maxn) {
        seen_at[curr] = iter;
        pos[curr] = seq.size();
      }
      seq.push_back(curr);

      curr = dfactorial(curr);
    }

    answer_count += (start < maxn) * (chain_len[start] == targ);
    seq.clear();
  }

  std::cout << answer_count << std::endl;
  return 0;
}
