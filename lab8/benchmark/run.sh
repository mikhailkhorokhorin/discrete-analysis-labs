#!/usr/bin/env bash
set -euo pipefail

dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
benchmark="$1"

for objects in 6 8 9 1000 2000 5000 10000 100000 1000000; do
    python3 "$dir/generator.py" "$objects" "$((objects * 2))"
    echo "N=$objects M=$((objects * 2))"
    "$benchmark" < "$dir/tests.txt"
done
