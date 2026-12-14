#!/usr/bin/env bash
set -euo pipefail

dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
benchmark="$1"

for alphabet in 26 2; do
    for length in 1000 2000 5000 10000 20000 50000 100000 200000 500000 1000000; do
        python3 "$dir/generator.py" "$length" "$alphabet"
        echo "n=$length alphabet=$alphabet"
        "$benchmark" < "$dir/tests.txt"
    done
done
