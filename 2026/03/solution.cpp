#include <cassert>
#include <cstdint>
#include <fstream>
#include <print>
#include <string>
#include <vector>
using namespace std;
int main() {
  string file{"input.txt"};
  ifstream fin(file);
  vector<string> grid;
  while (getline(fin, file)) {
    grid.push_back(file);
  }
  const auto n{grid.size()};
  uint16_t counter{0u};
  uint16_t rotated_counter{0u};
  for (auto i{0u}; i < n; ++i) {
    for (auto j{0u}; j < n; ++j) {
      for (auto k{1u}; i + k < n && j + k < n; ++k) {
        if (grid[i][j] == '#' && grid[i + k][j] == '#' &&
            grid[i][j + k] == '#' && grid[i + k][j + k] == '#') {
          counter++;
        }

        // code for part two
        for (auto l{1u}; l < k; ++l) {
          if (grid[i][j + l] == '#' && grid[i + k - l][j] == '#' &&
              grid[i + l][j + k] == '#' && grid[i + k][j + k - l] == '#') {
            rotated_counter++;
          }
        }
      }
    }
  }
  println("First part: {}", counter);
  println("Second part: {}", rotated_counter + counter);
}
