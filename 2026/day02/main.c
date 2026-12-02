#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long get_distance(char *waypoints, char *program) {
  long program_pos = 0;
  long waypoint_pos = 0;

  int travel_distance = 0;
  long total_distance = 0;

  while (program[program_pos] != '\0' && program[program_pos] != '\n') {
    while (
        //
        program[program_pos] != waypoints[waypoint_pos] ||
        travel_distance < 1 // in case first command is "r"
    ) {
      travel_distance++;
      waypoint_pos = (waypoint_pos + 1) % 6;
    }

    total_distance += travel_distance;
    travel_distance = 1;

    waypoint_pos = (waypoint_pos + 1) % 6;

    program_pos++;
  }

  return total_distance;
}

int find_index(char *waypoints, char c_to_find) {
  char *c_to_find_ptr = strchr(waypoints, c_to_find);

  if (c_to_find_ptr != NULL) {
    return c_to_find_ptr - waypoints;
  }

  return -1;
}

int main(int argc, char **argv) {
  FILE *fp = fopen(argc > 1 ? argv[1] : "input.txt", "r");

  if (fp == NULL) {
    printf("no such file\n");
    return 1;
  }

  fseek(fp, 0, SEEK_END);
  long len = ftell(fp);
  rewind(fp);

  char *input = malloc(len + 1);

  if (input && !fgets(input, len + 1, fp)) {
    free(input);
    fclose(fp);
    return 1;
  }

  fclose(fp);

  char *waypoints = "roygbv";

  printf("Part1: %ld\n", get_distance(waypoints, input));

  // Part 2
  // ===
  char *copy = malloc(len + 1);

  int waypoints_pos = 0;
  int copy_pos = 0;
  int found_next_wp = find_index(input, waypoints[waypoints_pos]);

  for (int i = 0; i < 6; i++) {
    while (found_next_wp != -1) {
      copy[copy_pos++] = waypoints[waypoints_pos];
      input[found_next_wp] = '*';
      found_next_wp = find_index(input, waypoints[waypoints_pos]);
    }

    waypoints_pos = (waypoints_pos - 1 + 6) % 6;
    found_next_wp = find_index(input, waypoints[waypoints_pos]);
  }

  copy[copy_pos] = '\0';

  printf("Part2: %ld\n", get_distance(waypoints, copy));

  free(input);
  free(copy);

  return 0;
}