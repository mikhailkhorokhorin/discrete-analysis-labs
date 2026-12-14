#!/usr/bin/env bash
set -euo pipefail

dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
benchmark="$1"

run() {
    echo "$1 $2"
    python3 "$dir/generator.py" "$1" "$2" | "$benchmark"
}

run dense 9
run forward 3000
run reverse 3000
run ring 3000
run fan 3000
run reverse 100001
