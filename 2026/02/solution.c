#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char cmds_reversed[6] = {'r', 'v', 'b', 'g', 'y', 'o'};

int main() {
  uint8_t arr[256];
  arr['r'] = 0;
  arr['o'] = 1;
  arr['y'] = 2;
  arr['g'] = 3;
  arr['b'] = 4;
  arr['v'] = 5;
  char *file_name = "input.txt";
  FILE *file = fopen(file_name, "r");
  if (file == NULL) {
    perror(strerror(errno));
    return 1;
  }
  char command[1024];
  fgets(command, 1024, file);
  uint16_t total_distance = 0;
  uint16_t cmd_count[26] = {0}; // needed for the second part
  char curr_char = 'r';
  for (uint16_t i = 0; command[i] > 40; i++) {
    total_distance += arr[command[i]] - arr[curr_char];
    if (arr[command[i]] <= arr[curr_char]) {
      total_distance += 6;
    }
    curr_char = command[i];
    cmd_count[command[i] - 97]++;
  }
  int16_t total_distance_modified = 0;
  uint8_t diff = 0;
  for (int i = 0; i < 6; ++i) {
    if (cmd_count[cmds_reversed[i] - 97] == 0) {
      diff++;
    } else {
      total_distance_modified -= diff;
      diff = 1;
    }
    total_distance_modified += 6 * cmd_count[cmds_reversed[i] - 97];
  }
  printf("First part: %d\n", total_distance);
  printf("Secont part: %d\n", total_distance_modified);
  fclose(file);
  return 0;
}
