#!/bin/sh
# Runs the scheduler on each tests/*.txt file and compares the result with the .out file.
cd "$(dirname "$0")/.." || exit 1
failed=0
for input in tests/*.txt; do
  if ./scheduler "$input" | diff "${input%.txt}.out" -; then
    echo "ok   $input"
  else
    echo "FAIL $input"
    failed=1
  fi
done
exit $failed
