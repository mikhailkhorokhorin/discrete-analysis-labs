import random
import sys
from pathlib import Path

OUTPUT_PATH = Path(__file__).resolve().parent / "tests.txt"
DEFAULT_SEED = 42


def generate(objects: int, constraints: int, rng: random.Random) -> str:
    order = list(range(1, objects + 1))
    rng.shuffle(order)
    lines = [f"{objects} {constraints}"]
    for _ in range(constraints):
        first = rng.randrange(objects - 1)
        second = rng.randrange(first + 1, objects)
        lines.append(f"{order[first]} {order[second]}")
    return "".join(f"{line}\n" for line in lines)


def main() -> None:
    if len(sys.argv) < 3:
        print("Usage: python3 generator.py <objects> <constraints> [seed]")
        sys.exit(1)

    objects = int(sys.argv[1])
    constraints = int(sys.argv[2])
    seed = int(sys.argv[3]) if len(sys.argv) > 3 else DEFAULT_SEED

    if objects < 2 or constraints < 0:
        print("objects must be at least 2 and constraints must be non-negative")
        sys.exit(1)

    OUTPUT_PATH.write_text(
        generate(objects, constraints, random.Random(seed)), encoding="utf-8"
    )


if __name__ == "__main__":
    main()
