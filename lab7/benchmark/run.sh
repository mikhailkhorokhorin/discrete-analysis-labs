#!/usr/bin/env bash
set -euo pipefail

dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
benchmark="$1"

for size in 8 10 12 14 100 250 500 1000; do
    python3 "$dir/generator.py" "$size" "$size"
    echo "N=$size"
    "$benchmark" < "$dir/tests.txt"
done
