import random
import string
import sys
from pathlib import Path

OUTPUT_PATH = Path(__file__).resolve().parent / "tests.txt"
DEFAULT_ALPHABET = 26
DEFAULT_SEED = 42


def generate(length: int, alphabet: int, rng: random.Random) -> str:
    letters = string.ascii_lowercase[:alphabet]
    return "compress\n" + "".join(rng.choice(letters) for _ in range(length)) + "\n"


def main() -> None:
    if len(sys.argv) < 2:
        print("Usage: python3 generator.py <length> [alphabet] [seed]")
        sys.exit(1)

    length = int(sys.argv[1])
    alphabet = int(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_ALPHABET
    seed = int(sys.argv[3]) if len(sys.argv) > 3 else DEFAULT_SEED

    if length < 1 or not 1 <= alphabet <= len(string.ascii_lowercase):
        print("length must be positive and alphabet must be between 1 and 26")
        sys.exit(1)

    OUTPUT_PATH.write_text(
        generate(length, alphabet, random.Random(seed)), encoding="utf-8"
    )


if __name__ == "__main__":
    main()
