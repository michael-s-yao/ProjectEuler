#include<algorithm>
#include<iostream>
#include<random>
#include<vector>

int roll_die(std::mt19937& rng, int sides) {
  return 1 + static_cast<int>(rng() % sides);
}

int next_railroad(int pos) {
  if (pos < 5)
    return 5;
  else if (pos < 15)
    return 15;
  else if (pos < 25)
    return 25;
  else if (pos < 35)
    return 35;
  else
    return 5;
}

int next_utility(int pos) {
  if (pos < 12)
    return 12;
  else if (pos < 28)
    return 28;
  return 12;
}

int step(
  int pos, std::mt19937 &rng, std::vector<int>& CC, std::vector<int>& CH
) {
  // Square 30 means go to JAIL (10).
  if (pos == 30)
    return 10;

  int pick;

  // Community Chest: squares 2, 17, 33
  if (pos == 2 || pos == 17 || pos == 33) {
    if ((pick = CC[rng() % CC.size()]) >= 0)
      return pick;
    return pos;
  }

  // Chance: squares 7, 22, 36
  if (pos == 7 || pos == 22 || pos == 36) {
    if ((pick = CH[rng() % CH.size()]) == -2) {
      return next_railroad(pos);
    } else if (pick == -3) {
      return next_utility(pos);
    } else if (pick == -4) {
      int newpos = (pos + 40 - 3) % 40;
      if (newpos == 2 || newpos == 17 || newpos == 33)
        if ((pick = CC[rng() % CC.size()]) >= 0)
          return pick;
      if (newpos == 30)
        return 10;
      return newpos;
    } else if (pick >= 0) {
      return pick;
    } else {
      return pos;
    }
  }

  return pos;
}

int main() {
  const int seed = 84, num_sides = 4, num_simulated_turns = 10000000;
  std::mt19937 rng(seed);

  // CC: 16 cards: advance to GO (0), go to JAIL (10), others do nothing.
  std::vector<int> CC = {0, 10};
  for (int i = 2; i < 16; i++)
    CC.push_back(-1);

  // CH: 16 cards with specific effects: advance to GO (0), go to JAIL (10),
  // go to C1 (11), go to E3 (24), go to H2 (39), go to R1 (5), go to next
  // R (encoded -2), go to next R (again), go to next U (encoded -3), to back
  // 3 spaces (encoded -4), others do nothing.
  std::vector<int> CH = {0, 10, 11, 24, 39, 5, -2, -2, -3, -4};
  for (int i = 10; i < 16; i++)
    CH.push_back(-1);

  std::vector<int> landings(40, 0);
  int pos = 0, consecutive_doubles, continue_turn, is_double, d1, d2;
  for (int turn = 0; turn < num_simulated_turns; turn++) {
    continue_turn = 1, consecutive_doubles = 0;
    while (continue_turn) {
      d1 = roll_die(rng, num_sides), d2 = roll_die(rng, num_sides);
      if ((is_double = (d1 == d2)))
        consecutive_doubles++;
      else
        consecutive_doubles = 0;

      if (consecutive_doubles == 3) {
        pos = 10;
        landings[pos]++;
        break;
      }

      pos = step((pos + d1 + d2) % 40, rng, CC, CH);
      landings[pos]++;
      continue_turn = 1 - is_double;
    }
  }

  std::vector<std::pair<int, int>> v;
  for (int i = 0; i < 40; i++)
    v.push_back({landings[i], i});
  std::sort(v.rbegin(), v.rend());

  std::cout << v[0].second << v[1].second << v[2].second << std::endl;
  return 0;
}
