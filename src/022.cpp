#include<algorithm>
#include<fstream>
#include<iostream>
#include<string>
#include<vector>

std::vector<std::string> names(const std::string filepath) {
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

int score(std::string x) {
  int sum = 0;
  for (size_t i = 0; i < x.size(); i++)
    sum += (x[i] - 'A' + 1);
  return sum;
}

void bubble_sort(std::vector<std::string> &arr) {
  bool swapped;
  for (size_t i = 0; i < arr.size() - 1; i++) {
    swapped = false;
    for (size_t j = 0; j < arr.size() - i - 1; j++) {
      if (arr[j] <= arr[j + 1])
        continue;
      swap(arr[j], arr[j + 1]);
      swapped = true;
    }
    if (!swapped)
      break;
  }
}

int main() {
  std::vector<std::string> n = names("docs/0022_names.txt");
  bubble_sort(n);
  int sum = 0;
  for (size_t i = 0; i < n.size(); i++)
    sum += (i + 1) * score(n[i]);
  std::cout << sum << std::endl;
  return 0;
}
