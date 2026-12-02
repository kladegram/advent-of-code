#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/day$(printf '%02d' "$((10#$1))")"
gcc -std=c17 -O2 -g -Wall -Wextra -fsanitize=address,undefined main.c -o main
./main "${2:-input.txt}"