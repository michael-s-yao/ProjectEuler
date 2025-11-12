#include<iostream>
#include<limits>
#include<unordered_set>
#include<vector>

void search(
  int start,
  int depth,
  int prod,
  int sum,
  const int& maxk,
  const int& flim,
  std::vector<int>& best
) {
  int ndepth, nprod, nsum, k;
  for (int f = start; f <= flim / prod; f++) {
    ndepth = depth + 1;
    nprod = prod * f;
    nsum = sum + f;
    if (nprod > flim)
      break;
    else if ((k = nprod - nsum + ndepth) <= maxk && nprod < best[k])
      best[k] = nprod;
    search(f, ndepth, nprod, nsum, maxk, flim, best);
  }
}

int main() {
  const int maxk = 12000, flim = 100000;
  std::vector<int> best(maxk + 1, std::numeric_limits<int>::max());

  search(2, 0, 1, 0, maxk, flim, best);

  std::unordered_set<int> sols;
  for (int k = 2; k <= maxk; k++)
    if (best[k] != std::numeric_limits<int>::max())
      sols.insert(best[k]);

  int total = 0;
  for (const int& val : sols)
    total += val;
  std::cout << total << std::endl;
  return 0;
}
