import argparse
import random


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("shape", choices=["forward", "reverse", "ring", "dense", "fan"])
    parser.add_argument("vertices", type=int)
    parser.add_argument("--seed", type=int, default=42)
    args = parser.parse_args()
    n = args.vertices
    if not 3 <= n <= 300_000:
        parser.error("expected 3 to 300000 vertices")
    edge_counts = {
        "forward": n - 1,
        "reverse": n - 1,
        "ring": 2 * n,
        "dense": n * (n - 1),
        "fan": 2 * (n // 2) - 1 + (n - n // 2 - 1),
    }
    if edge_counts[args.shape] > 100_000:
        parser.error("this shape exceeds 100000 edges")

    rng = random.Random(args.seed)
    potential = [rng.randrange(-1000, 1001) for _ in range(n)]
    start, finish = (n, 1) if args.shape == "reverse" else (1, n)
    print(n, edge_counts[args.shape], start, finish)

    def emit(u: int, v: int) -> None:
        weight = rng.randrange(11) + potential[v] - potential[u]
        print(u + 1, v + 1, weight)

    if args.shape == "fan":
        hub = n // 2
        for u in range(hub):
            print(u + 1, hub + 1, -u)
            if u + 1 < hub:
                print(u + 1, u + 2, 0)
        for v in range(hub + 1, n):
            print(hub + 1, v + 1, 0)
    elif args.shape == "dense":
        for u in range(n):
            for v in range(n):
                if u != v:
                    emit(u, v)
    elif args.shape == "ring":
        for u in range(n):
            emit(u, (u + 1) % n)
            emit(u, (u + 2) % n)
    else:
        for u in range(n - 1):
            if args.shape == "forward":
                emit(u, u + 1)
            else:
                emit(u + 1, u)


if __name__ == "__main__":
    main()
