#include<algorithm>
#include<limits>
#include<map>
#include<iostream>
#include<vector>

bool is_prime(uint64_t n);

uint64_t concat(uint64_t a, uint64_t b);

bool is_valid_pair(uint64_t a, uint64_t b, std::map<uint64_t, bool>& cache);

void dfs(
  std::vector<size_t>& idxs,
  std::vector<size_t>& candidates,
  std::vector<uint64_t>& primes,
  std::map<uint64_t, bool>& cache,
  uint64_t& min_sum,
  std::vector<size_t>& best,
  const size_t targ
);

int main() {
  const int maxn = 10000;
  const size_t targ = 5;

  std::vector<uint64_t> primes = {2};
  for (uint64_t n = 3; n <= maxn; n += 2)
    if (is_prime(n))
      primes.push_back(n);

  std::vector<std::vector<uint64_t>> adj(primes.size());
  std::map<uint64_t, bool> pair_cache;

  for (size_t i = 0; i < primes.size(); i++)
    for (size_t j = i + 1; j < primes.size(); j++)
      if (is_valid_pair(primes[i], primes[j], pair_cache))
        adj[i].push_back(j);

  uint64_t min_sum = std::numeric_limits<uint64_t>::max();
  std::vector<size_t > best, initial, curr;
  for (size_t i = 0; i < primes.size(); i++)
    initial.push_back(i);
  dfs(curr, initial, primes, pair_cache, min_sum, best, targ);

  std::cout << min_sum << std::endl;
  return 0;
}

bool is_prime(uint64_t n) {
  if (n < 2)
    return false;
  else if (n == 2)
    return true;
  for (uint64_t i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

uint64_t concat(uint64_t a, uint64_t b) {
  uint64_t p = 10;
  while (p <= b)
    p *= 10;
  return (a * p) + b;
}

bool is_valid_pair(uint64_t a, uint64_t b, std::map<uint64_t, bool>& cache) {
  uint64_t key = (a << 32) ^ b;
  if (cache.find(key) != cache.end())
    return cache[key];
  cache[key] = is_prime(concat(a, b)) && is_prime(concat(b, a));
  return cache[key];
};

void dfs(
  std::vector<size_t>& idxs,
  std::vector<size_t>& candidates,
  std::vector<uint64_t>& primes,
  std::map<uint64_t, bool>& cache,
  uint64_t& min_sum,
  std::vector<size_t>& best,
  const size_t targ
) {
  uint64_t sum = 0;
  if (idxs.size() == targ) {
    for (const size_t& idx : idxs)
      sum += primes[idx];
    if (sum < min_sum)
      min_sum = sum, best = idxs;
    return;
  }

  size_t remaining = targ - idxs.size();
  if (!candidates.empty()) {
    for (const size_t& idx : idxs)
      sum += primes[idx];
    for (size_t i = 0; i < std::min(candidates.size(), remaining); i++)
      sum += primes[candidates[i]];
    if (sum >= min_sum)
      return;
  }

  for (size_t ci = 0; ci < candidates.size(); ci++) {
    int i = candidates[ci];
    sum = 0;
    for (const size_t& idx : idxs)
      sum += primes[idx];
    if (sum + primes[i] >= min_sum)
      continue;

    std::vector<size_t> new_candidates;
    size_t cand;
    bool is_valid;
    for (size_t k = ci + 1; k < candidates.size(); k++) {
      cand = candidates[k];
      if (is_valid_pair(primes[i], primes[cand], cache)) {
        is_valid = true;
        for (const size_t& prev : idxs)
          if (!is_valid_pair(primes[prev], primes[cand], cache)) {
            is_valid = false;
            break;
          }
        if (is_valid)
          new_candidates.push_back(cand);
      }
    }

    idxs.push_back(i);
    if (new_candidates.size() + 1 >= remaining)
      dfs(idxs, new_candidates, primes, cache, min_sum, best, targ);
    idxs.pop_back();
  }
};
