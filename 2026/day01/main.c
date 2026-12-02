#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int number;
  size_t count;
} IDs;

int compare_numbers(const void *a, const void *b) {
  int int_a = *(const int *)a;
  int int_b = *(const int *)b;

  return (int_a > int_b) - (int_a < int_b);
}

int compare_count(const void *a, const void *b) {
  const IDs *item_a = (const IDs *)a;
  const IDs *item_b = (const IDs *)b;

  if (item_b->count != item_a->count) {
    return (item_b->count > item_a->count) - (item_b->count < item_a->count);
  }

  return (item_a->number > item_b->number) - (item_a->number < item_b->number);
}

int main(int argc, char **argv) {
  FILE *fp = fopen(argc > 1 ? argv[1] : "input.txt", "r");

  if (fp == NULL) {
    printf("no such file\n");
    return 1;
  }

  // Read numbers from file
  // ===
  int *numbers = NULL;
  size_t count = 0;
  size_t capacity = 0;
  int num;

  while (fscanf(fp, "%d", &num) == 1) {
    if (count == capacity) {
      capacity = (capacity == 0) ? 16 : capacity * 2;

      int *temp = realloc(numbers, capacity * sizeof(int));

      if (temp == NULL) {
        free(numbers);
        fclose(fp);
        return 1;
      }

      numbers = temp;
    }

    numbers[count++] = num;
  }

  fclose(fp);

  if (count == 0) {
    printf("numbers not found\n");
    free(numbers);
    return 0;
  }

  // Sort numbers
  // ===
  qsort(numbers, count, sizeof(int), compare_numbers);

  // Update count
  // ====
  IDs *items = malloc(count * sizeof(IDs));

  size_t unique_count = 0;
  size_t current_count = 1;

  for (size_t i = 1; i <= count; i++) {
    if (i == count || numbers[i] != numbers[i - 1]) {
      items[unique_count].number = numbers[i - 1];
      items[unique_count].count = current_count;
      unique_count++;
      current_count = 1;
    } else {
      current_count++;
    }
  }

  free(numbers);

  // Sort by count
  // ===
  qsort(items, unique_count, sizeof(IDs), compare_count);

  printf("Part1: %d\n", items[0].number * items[1].number * items[2].number);
  printf("Part2: %d\n", items[unique_count - 1].number *
                            items[unique_count - 2].number *
                            items[unique_count - 3].number);

  free(items);

  return 0;
}