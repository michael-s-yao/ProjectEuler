#include<array>
#include<cmath>
#include<fstream>
#include<iostream>
#include<sstream>
#include<string>
#include<vector>

const int grid_size = 9;

std::vector<std::array<std::array<int, grid_size>, grid_size>> read_data(
  const std::string& filename
);

bool solve(std::array<std::array<int, grid_size>, grid_size>& grid);

bool valid(
  const std::array<std::array<int, grid_size>, grid_size>& grid,
  int row,
  int col,
  int val
);

int main() {
  const std::string filename = "docs/0096_sudoku.txt";
  std::vector<std::array<std::array<int, grid_size>, grid_size>> grids = (
    read_data(filename)
  );

  int sum = 0;
  for (std::array<std::array<int, grid_size>, grid_size> grid : grids) {
    if (!solve(grid)) {
      std::cerr << "Error: No solution found" << std::endl;
      return 1;
    }
    sum += (100 * grid[0][0]) + (10 * grid[0][1]) + grid[0][2];
  }

  std::cout << sum << std::endl;
  return 0;
}

std::vector<std::array<std::array<int, grid_size>, grid_size>> read_data(
  const std::string& filename
) {
  std::vector<std::array<std::array<int, grid_size>, grid_size>> grids;
  std::ifstream infile(filename);
  if (!infile.is_open()) {
    std::cerr << "Error: Cannot open " << filename << std::endl;
    exit(1);
  }

  std::string line;
  std::array<std::array<int, grid_size>, grid_size> grid;
  int row = 0;
  while (std::getline(infile, line)) {
    if (line.empty())
      continue;

    if (line.rfind("Grid", 0) && static_cast<int>(line.size()) >= grid_size) {
      for (int col = 0; col < 9; col++)
        grid[row][col] = line[col] - '0';
      row++;
    }

    if (row == 9) {
      grids.push_back(grid);
      row = 0;
    }
  }

  infile.close();
  return grids;
}

bool solve(std::array<std::array<int, grid_size>, grid_size>& grid) {
  for (int row = 0; row < grid_size; row++) {
    for (int col = 0; col < grid_size; col++) {
      if (grid[row][col] != 0)
        continue;

      for (int val = 1; val <= grid_size; val++) {
        if (!valid(grid, row, col, val))
          continue;
        grid[row][col] = val;
        if (solve(grid))
          return true;
        grid[row][col] = 0;
      }
      return false;
    }
  }
  return true;
}

bool valid(
  const std::array<std::array<int, grid_size>, grid_size>& grid,
  int row,
  int col,
  int val
) {
  for (int i = 0; i < grid_size; i++)
    if (grid[row][i] == val || grid[i][col] == val)
      return false;
  int bsize = static_cast<int>(sqrt(static_cast<double>(grid_size)));
  int br = (row / bsize) * bsize, bc = (col / bsize) * bsize;
  for (int i = br; i < br + bsize; i++)
    for(int j = bc; j < bc + bsize; j++)
      if (grid[i][j] == val)
        return false;
  return true;
}
