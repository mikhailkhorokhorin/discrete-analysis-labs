import random
import sys
from pathlib import Path

OUTPUT_PATH = Path(__file__).resolve().parent / "tests.txt"
DEFAULT_MAX_VALUE = 1000
DEFAULT_SEED = 42


def generate(rows: int, columns: int, max_value: int, rng: random.Random) -> str:
    lines = [f"{rows} {columns}"]
    for _ in range(rows):
        lines.append(" ".join(str(rng.randint(1, max_value)) for _ in range(columns)))
    return "".join(f"{line}\n" for line in lines)


def main() -> None:
    if len(sys.argv) < 3:
        print("Usage: python3 generator.py <rows> <columns> [max_value] [seed]")
        sys.exit(1)

    rows = int(sys.argv[1])
    columns = int(sys.argv[2])
    max_value = int(sys.argv[3]) if len(sys.argv) > 3 else DEFAULT_MAX_VALUE
    seed = int(sys.argv[4]) if len(sys.argv) > 4 else DEFAULT_SEED

    if rows < 1 or columns < 1 or max_value < 1:
        print("rows, columns and max_value must be positive")
        sys.exit(1)

    OUTPUT_PATH.write_text(
        generate(rows, columns, max_value, random.Random(seed)), encoding="utf-8"
    )


if __name__ == "__main__":
    main()
