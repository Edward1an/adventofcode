#include <array>
#include <fstream>
#include <print>
#include <string>
#include <utility>
using namespace std;

int main() {
  string file{"input.txt"};
  ifstream fin(file);
  array<int, 999> ids{};
  pair first{0, 0}, second{0, 0}, third{0, 0}, firstS{1000, 0},
      secondS{1000, 0}, thirdS{1000, 0};
  while (getline(fin, file)) {
    ids[stoi(file)]++;
  }
  for (auto i{0}; i < 999; ++i) {

    if (ids[i] == 0)
      continue;

    if (ids[i] > first.first) {
      third = second;
      second = first;
      first = {ids[i], i};
    } else if (ids[i] > second.first) {
      third = second;
      second = {ids[i], i};
    } else if (ids[i] > third.first) {
      third = {ids[i], i};
    }
    // Second part
    if (ids[i] < firstS.first) {
      thirdS = secondS;
      secondS = firstS;
      firstS = {ids[i], i};
    } else if (ids[i] < secondS.first) {
      thirdS = secondS;
      secondS = {ids[i], i};
    } else if (ids[i] < thirdS.first) {
      thirdS = {ids[i], i};
    }
  }
  println("First task: {}", first.second * second.second * third.second);
  println("Second task: {}", firstS.second * secondS.second * thirdS.second);
}
